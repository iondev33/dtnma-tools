/*
 * Copyright (c) 2011-2025 The Johns Hopkins University Applied Physics
 * Laboratory LLC.
 *
 * This file is part of the Delay-Tolerant Networking Management
 * Architecture (DTNMA) Tools package.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *     http://www.apache.org/licenses/LICENSE-2.0
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/** @file
 * This is the implementation of the ADM module "jpl-ltp-agent" for the
 * C-language reference DA. This ADM provides access to LTP span statistics
 * by calling LTP instrumentation APIs directly.
 */

#include "ltp_adm_agent.h"
#include "ion_adm_admin.h"  /* For refda_adm_ion_is_attached() */
#include "refda/agent.h"
#include "refda/register.h"
#include "refda/edd_prod_ctx.h"
#include <cace/amm/semtype.h>
#include <cace/ari/text.h>
#include <cace/util/logging.h>
#include <cace/util/defs.h>

/* ION/LTP headers */
#include <ion.h>
#include <ltp.h>
#include <ltpnm.h>

/* Track whether LTP is attached */
static int ltp_attached = 0;

/*
 * EDD: heap-bytes-reserved
 * Returns LTP heap bytes reserved
 */
static void refda_adm_ltp_agent_edd_heap_reserved(refda_edd_prod_ctx_t *ctx)
{
    cace_ari_t result = CACE_ARI_INIT_UNDEFINED;

    if (!ltp_attached)
    {
        CACE_LOG_WARNING("LTP not attached, cannot get heap-reserved");
        refda_edd_prod_ctx_set_result_move(ctx, &result);
        return;
    }

    unsigned long reserved = 0;
    unsigned long occupied = 0;
    ltpnm_resources(&reserved, &occupied);
    cace_ari_set_uvast(&result, (uint64_t)reserved);

    refda_edd_prod_ctx_set_result_move(ctx, &result);
}

/*
 * EDD: heap-bytes-occupied
 * Returns LTP heap bytes occupied
 */
static void refda_adm_ltp_agent_edd_heap_occupied(refda_edd_prod_ctx_t *ctx)
{
    cace_ari_t result = CACE_ARI_INIT_UNDEFINED;

    if (!ltp_attached)
    {
        CACE_LOG_WARNING("LTP not attached, cannot get heap-occupied");
        refda_edd_prod_ctx_set_result_move(ctx, &result);
        return;
    }

    unsigned long reserved = 0;
    unsigned long occupied = 0;
    ltpnm_resources(&reserved, &occupied);
    cace_ari_set_uvast(&result, (uint64_t)occupied);

    refda_edd_prod_ctx_set_result_move(ctx, &result);
}

/*
 * Helper: Get engine ID from parameter
 */
static int get_engine_id_param(refda_edd_prod_ctx_t *ctx, uvast *engine_id)
{
    const cace_ari_t *param = refda_edd_prod_ctx_get_aparam_index(ctx, 0);
    if (!param)
    {
        CACE_LOG_ERR("Missing engine-id parameter");
        return -1;
    }

    uint64_t val;
    if (cace_ari_get_uvast(param, &val))
    {
        CACE_LOG_ERR("Invalid engine-id parameter type");
        return -1;
    }

    *engine_id = (uvast)val;
    return 0;
}

/*
 * Helper: Get span statistics for an engine
 */
static int get_span_stats(uvast engine_id, NmltpSpan *stats)
{
    if (!ltp_attached)
    {
        return -1;
    }

    int success = 0;
    ltpnm_span_get(engine_id, stats, &success);
    return success ? 0 : -1;
}

/*
 * Macro for parameterized span EDDs
 */
#define DEFINE_SPAN_EDD(func_name, field, ari_setter) \
static void func_name(refda_edd_prod_ctx_t *ctx) \
{ \
    cace_ari_t result = CACE_ARI_INIT_UNDEFINED; \
    uvast engine_id; \
    if (get_engine_id_param(ctx, &engine_id) == 0) \
    { \
        NmltpSpan stats; \
        if (get_span_stats(engine_id, &stats) == 0) \
        { \
            ari_setter(&result, (uint64_t)stats.field); \
        } \
    } \
    refda_edd_prod_ctx_set_result_move(ctx, &result); \
}

/* Define all parameterized span EDDs */
DEFINE_SPAN_EDD(refda_adm_ltp_edd_remote_engine, remoteEngineNbr, cace_ari_set_uvast)
DEFINE_SPAN_EDD(refda_adm_ltp_edd_cur_export_sess, currentExportSessions, cace_ari_set_uvast)
DEFINE_SPAN_EDD(refda_adm_ltp_edd_cur_out_seg, currentOutboundSegments, cace_ari_set_uvast)
DEFINE_SPAN_EDD(refda_adm_ltp_edd_cur_import_sess, currentImportSessions, cace_ari_set_uvast)
DEFINE_SPAN_EDD(refda_adm_ltp_edd_cur_in_seg, currentInboundSegments, cace_ari_set_uvast)
DEFINE_SPAN_EDD(refda_adm_ltp_edd_out_seg_q_cnt, outputSegQueuedCount, cace_ari_set_uvast)
DEFINE_SPAN_EDD(refda_adm_ltp_edd_out_seg_q_bytes, outputSegQueuedBytes, cace_ari_set_uvast)
DEFINE_SPAN_EDD(refda_adm_ltp_edd_out_ckpt_xmit, outputCkptXmitCount, cace_ari_set_uvast)
DEFINE_SPAN_EDD(refda_adm_ltp_edd_out_pos_ack, outputPosAckRecvCount, cace_ari_set_uvast)
DEFINE_SPAN_EDD(refda_adm_ltp_edd_out_neg_ack, outputNegAckRecvCount, cace_ari_set_uvast)
DEFINE_SPAN_EDD(refda_adm_ltp_edd_out_cancel_recv, outputCancelRecvCount, cace_ari_set_uvast)
DEFINE_SPAN_EDD(refda_adm_ltp_edd_out_complete, outputCompleteCount, cace_ari_set_uvast)
DEFINE_SPAN_EDD(refda_adm_ltp_edd_in_red_cnt, inputSegRecvRedCount, cace_ari_set_uvast)
DEFINE_SPAN_EDD(refda_adm_ltp_edd_in_red_bytes, inputSegRecvRedBytes, cace_ari_set_uvast)
DEFINE_SPAN_EDD(refda_adm_ltp_edd_in_green_cnt, inputSegRecvGreenCount, cace_ari_set_uvast)
DEFINE_SPAN_EDD(refda_adm_ltp_edd_in_green_bytes, inputSegRecvGreenBytes, cace_ari_set_uvast)
DEFINE_SPAN_EDD(refda_adm_ltp_edd_in_complete, inputCompleteCount, cace_ari_set_uvast)

/*
 * EDD: span-last-reset-time (special - returns time_t)
 */
static void refda_adm_ltp_edd_reset_time(refda_edd_prod_ctx_t *ctx)
{
    cace_ari_t result = CACE_ARI_INIT_UNDEFINED;

    uvast engine_id;
    if (get_engine_id_param(ctx, &engine_id) == 0)
    {
        NmltpSpan stats;
        if (get_span_stats(engine_id, &stats) == 0)
        {
            /* Convert time_t to TP (time point) */
            cace_ari_set_uvast(&result, (uint64_t)stats.lastResetTime);
        }
    }

    refda_edd_prod_ctx_set_result_move(ctx, &result);
}

/*
 * EDD: engine-list
 * Returns a table of known remote engine IDs
 */
static void refda_adm_ltp_edd_engine_list(refda_edd_prod_ctx_t *ctx)
{
    cace_ari_t result = CACE_ARI_INIT_UNDEFINED;

    if (!ltp_attached)
    {
        CACE_LOG_WARNING("LTP not attached, cannot get engine-list");
        refda_edd_prod_ctx_set_result_move(ctx, &result);
        return;
    }

    /* Get list of engine IDs */
    uvast engineIds[64];  /* Reasonable max */
    int numIds = 0;
    ltpnm_spanEngineIds_get(engineIds, &numIds);

    /* Create table with one column: engine-id */
    cace_ari_tbl_t *table = cace_ari_set_tbl(&result, NULL);
    cace_ari_tbl_reset(table, 1, 0);

    for (int i = 0; i < numIds; i++)
    {
        cace_ari_t row[1];
        cace_ari_init(&row[0]);
        cace_ari_set_uvast(&row[0], engineIds[i]);
        cace_ari_tbl_move_row_array(table, row);
    }

    refda_edd_prod_ctx_set_result_move(ctx, &result);
}

/*
 * Helper macro to register an EDD without parameters
 */
#define REGISTER_EDD(adm, name, enum_id, ari_type, callback) \
    do { \
        refda_amm_edd_desc_t *objdata = CACE_MALLOC(sizeof(refda_amm_edd_desc_t)); \
        refda_amm_edd_desc_init(objdata); \
        cace_ari_t typeref = CACE_ARI_INIT_UNDEFINED; \
        cace_ari_set_aritype(&typeref, ari_type); \
        cace_amm_type_set_use_ref_move(&(objdata->prod_type), &typeref); \
        objdata->produce = callback; \
        refda_register_edd(adm, cace_amm_idseg_ref_withenum(name, enum_id), objdata); \
    } while (0)

/*
 * Helper macro to register a parameterized EDD
 */
#define REGISTER_EDD_PARAM(adm, name, enum_id, ari_type, callback) \
    do { \
        refda_amm_edd_desc_t *objdata = CACE_MALLOC(sizeof(refda_amm_edd_desc_t)); \
        refda_amm_edd_desc_init(objdata); \
        cace_ari_t typeref = CACE_ARI_INIT_UNDEFINED; \
        cace_ari_set_aritype(&typeref, ari_type); \
        cace_amm_type_set_use_ref_move(&(objdata->prod_type), &typeref); \
        objdata->produce = callback; \
        cace_amm_obj_desc_t *obj = refda_register_edd(adm, \
            cace_amm_idseg_ref_withenum(name, enum_id), objdata); \
        if (obj) { \
            cace_amm_formal_param_t *fparam = refda_register_add_param(obj, "engine-id"); \
            cace_ari_t ptype = CACE_ARI_INIT_UNDEFINED; \
            cace_ari_set_aritype(&ptype, CACE_ARI_TYPE_UVAST); \
            cace_amm_type_set_use_ref_move(&(fparam->typeobj), &ptype); \
        } \
    } while (0)

/*
 * ADM Initialization
 */
int refda_adm_jpl_ltp_agent_init(refda_agent_t *agent)
{
    CHKERR1(agent);
    CACE_LOG_DEBUG("Registering ADM: jpl-ltp-agent");
    REFDA_AGENT_LOCK(agent, REFDA_AGENT_ERR_LOCK_FAILED);

    /* Attempt to attach to LTP if not already attached */
    if (!ltp_attached && refda_adm_ion_is_attached())
    {
        if (ltpAttach() == 0)
        {
            ltp_attached = 1;
            CACE_LOG_INFO("Successfully attached to LTP for statistics collection");
        }
        else
        {
            CACE_LOG_WARNING("Failed to attach to LTP - LTP statistics will not be available");
        }
    }

    /* Create namespace: organization "jpl", model "ltp-agent" */
    cace_amm_obj_ns_t *adm = cace_amm_obj_store_add_ns(
        &(agent->objs),
        cace_amm_idseg_ref_withenum("jpl", 2),
        cace_amm_idseg_ref_withenum("ltp-agent", REFDA_ADM_JPL_LTP_AGENT_ENUM_ADM),
        "2025-01-29");

    if (adm)
    {
        /* Non-parameterized EDDs */
        REGISTER_EDD(adm, "heap-bytes-reserved",
                     REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_HEAP_RESERVED,
                     CACE_ARI_TYPE_UVAST,
                     refda_adm_ltp_agent_edd_heap_reserved);

        REGISTER_EDD(adm, "heap-bytes-occupied",
                     REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_HEAP_OCCUPIED,
                     CACE_ARI_TYPE_UVAST,
                     refda_adm_ltp_agent_edd_heap_occupied);

        /* Parameterized span EDDs */
        REGISTER_EDD_PARAM(adm, "span-remote-engine-nbr",
                           REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_REMOTE_ENGINE,
                           CACE_ARI_TYPE_UVAST,
                           refda_adm_ltp_edd_remote_engine);

        REGISTER_EDD_PARAM(adm, "span-cur-export-sessions",
                           REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_CUR_EXPORT_SESS,
                           CACE_ARI_TYPE_UVAST,
                           refda_adm_ltp_edd_cur_export_sess);

        REGISTER_EDD_PARAM(adm, "span-cur-outbound-segments",
                           REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_CUR_OUT_SEG,
                           CACE_ARI_TYPE_UVAST,
                           refda_adm_ltp_edd_cur_out_seg);

        REGISTER_EDD_PARAM(adm, "span-cur-import-sessions",
                           REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_CUR_IMPORT_SESS,
                           CACE_ARI_TYPE_UVAST,
                           refda_adm_ltp_edd_cur_import_sess);

        REGISTER_EDD_PARAM(adm, "span-cur-inbound-segments",
                           REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_CUR_IN_SEG,
                           CACE_ARI_TYPE_UVAST,
                           refda_adm_ltp_edd_cur_in_seg);

        REGISTER_EDD_PARAM(adm, "span-last-reset-time",
                           REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_RESET_TIME,
                           CACE_ARI_TYPE_UVAST,
                           refda_adm_ltp_edd_reset_time);

        REGISTER_EDD_PARAM(adm, "span-out-seg-queued-count",
                           REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_OUT_SEG_Q_CNT,
                           CACE_ARI_TYPE_UVAST,
                           refda_adm_ltp_edd_out_seg_q_cnt);

        REGISTER_EDD_PARAM(adm, "span-out-seg-queued-bytes",
                           REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_OUT_SEG_Q_BYTES,
                           CACE_ARI_TYPE_UVAST,
                           refda_adm_ltp_edd_out_seg_q_bytes);

        REGISTER_EDD_PARAM(adm, "span-out-ckpt-xmit-count",
                           REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_OUT_CKPT_XMIT,
                           CACE_ARI_TYPE_UVAST,
                           refda_adm_ltp_edd_out_ckpt_xmit);

        REGISTER_EDD_PARAM(adm, "span-out-pos-ack-recv-count",
                           REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_OUT_POS_ACK,
                           CACE_ARI_TYPE_UVAST,
                           refda_adm_ltp_edd_out_pos_ack);

        REGISTER_EDD_PARAM(adm, "span-out-neg-ack-recv-count",
                           REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_OUT_NEG_ACK,
                           CACE_ARI_TYPE_UVAST,
                           refda_adm_ltp_edd_out_neg_ack);

        REGISTER_EDD_PARAM(adm, "span-out-cancel-recv-count",
                           REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_OUT_CANCEL_RECV,
                           CACE_ARI_TYPE_UVAST,
                           refda_adm_ltp_edd_out_cancel_recv);

        REGISTER_EDD_PARAM(adm, "span-out-complete-count",
                           REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_OUT_COMPLETE,
                           CACE_ARI_TYPE_UVAST,
                           refda_adm_ltp_edd_out_complete);

        REGISTER_EDD_PARAM(adm, "span-in-seg-recv-red-count",
                           REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_IN_RED_CNT,
                           CACE_ARI_TYPE_UVAST,
                           refda_adm_ltp_edd_in_red_cnt);

        REGISTER_EDD_PARAM(adm, "span-in-seg-recv-red-bytes",
                           REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_IN_RED_BYTES,
                           CACE_ARI_TYPE_UVAST,
                           refda_adm_ltp_edd_in_red_bytes);

        REGISTER_EDD_PARAM(adm, "span-in-seg-recv-green-count",
                           REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_IN_GREEN_CNT,
                           CACE_ARI_TYPE_UVAST,
                           refda_adm_ltp_edd_in_green_cnt);

        REGISTER_EDD_PARAM(adm, "span-in-seg-recv-green-bytes",
                           REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_IN_GREEN_BYTES,
                           CACE_ARI_TYPE_UVAST,
                           refda_adm_ltp_edd_in_green_bytes);

        REGISTER_EDD_PARAM(adm, "span-in-complete-count",
                           REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_IN_COMPLETE,
                           CACE_ARI_TYPE_UVAST,
                           refda_adm_ltp_edd_in_complete);

        /* Engine list table */
        REGISTER_EDD(adm, "engine-list",
                     REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_ENGINE_LIST,
                     CACE_ARI_TYPE_TBL,
                     refda_adm_ltp_edd_engine_list);
    }

    REFDA_AGENT_UNLOCK(agent, REFDA_AGENT_ERR_LOCK_FAILED);
    return 0;
}

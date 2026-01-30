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
 * This is the implementation of the ADM module "jpl-ion-admin" for the
 * C-language reference DA. This ADM provides access to ION node statistics
 * and configuration by calling ION APIs directly.
 */

#include "ion_adm_admin.h"
#include "refda/agent.h"
#include "refda/register.h"
#include "refda/edd_prod_ctx.h"
#include <cace/amm/semtype.h>
#include <cace/ari/text.h>
#include <cace/util/logging.h>
#include <cace/util/defs.h>

/* ION headers */
#include <ion.h>
#include <sdr.h>
#include <zco.h>

/* Track whether ION is attached */
static int ion_attached = 0;

int refda_adm_ion_is_attached(void)
{
    return ion_attached;
}

/*
 * EDD: node-number
 * Returns the ION node's CBHE fully qualified node number (fqnn)
 */
static void refda_adm_ion_admin_edd_node_number(refda_edd_prod_ctx_t *ctx)
{
    cace_ari_t result = CACE_ARI_INIT_UNDEFINED;

    if (!ion_attached)
    {
        CACE_LOG_WARNING("ION not attached, cannot get node-number");
        refda_edd_prod_ctx_set_result_move(ctx, &result);
        return;
    }

    Sdr sdr = getIonsdr();
    Object iondbObj = getIonDbObject();

    if (sdr && iondbObj)
    {
        IonDB iondb;
        CHKVOID(sdr_begin_xn(sdr));
        sdr_read(sdr, (char *)&iondb, iondbObj, sizeof(IonDB));
        sdr_exit_xn(sdr);

        cace_ari_set_uvast(&result, iondb.ownFqnn);
    }
    else
    {
        CACE_LOG_ERR("Failed to get ION SDR or DB object");
    }

    refda_edd_prod_ctx_set_result_move(ctx, &result);
}

/*
 * EDD: version
 * Returns the ION version string
 */
static void refda_adm_ion_admin_edd_version(refda_edd_prod_ctx_t *ctx)
{
    cace_ari_t result = CACE_ARI_INIT_UNDEFINED;

    const char *version = getIonVersionNbr();
    if (version)
    {
        cace_ari_set_tstr(&result, version, false);
    }
    else
    {
        cace_ari_set_tstr(&result, "unknown", false);
    }

    refda_edd_prod_ctx_set_result_move(ctx, &result);
}

/*
 * EDD: clock-error
 * Returns the max clock error in seconds
 */
static void refda_adm_ion_admin_edd_clock_error(refda_edd_prod_ctx_t *ctx)
{
    cace_ari_t result = CACE_ARI_INIT_UNDEFINED;

    if (!ion_attached)
    {
        CACE_LOG_WARNING("ION not attached, cannot get clock-error");
        refda_edd_prod_ctx_set_result_move(ctx, &result);
        return;
    }

    Sdr sdr = getIonsdr();
    Object iondbObj = getIonDbObject();

    if (sdr && iondbObj)
    {
        IonDB iondb;
        CHKVOID(sdr_begin_xn(sdr));
        sdr_read(sdr, (char *)&iondb, iondbObj, sizeof(IonDB));
        sdr_exit_xn(sdr);

        cace_ari_set_uint(&result, (uint64_t)iondb.maxClockError);
    }

    refda_edd_prod_ctx_set_result_move(ctx, &result);
}

/*
 * EDD: clock-sync
 * Returns whether the clock is synchronized (boolean as uint)
 */
static void refda_adm_ion_admin_edd_clock_sync(refda_edd_prod_ctx_t *ctx)
{
    cace_ari_t result = CACE_ARI_INIT_UNDEFINED;

    if (!ion_attached)
    {
        CACE_LOG_WARNING("ION not attached, cannot get clock-sync");
        refda_edd_prod_ctx_set_result_move(ctx, &result);
        return;
    }

    Sdr sdr = getIonsdr();
    Object iondbObj = getIonDbObject();

    if (sdr && iondbObj)
    {
        IonDB iondb;
        CHKVOID(sdr_begin_xn(sdr));
        sdr_read(sdr, (char *)&iondb, iondbObj, sizeof(IonDB));
        sdr_exit_xn(sdr);

        cace_ari_set_bool(&result, iondb.clockIsSynchronized ? true : false);
    }

    refda_edd_prod_ctx_set_result_move(ctx, &result);
}

/*
 * EDD: production-rate
 * Returns the rate of local data production in bytes/sec
 */
static void refda_adm_ion_admin_edd_production_rate(refda_edd_prod_ctx_t *ctx)
{
    cace_ari_t result = CACE_ARI_INIT_UNDEFINED;

    if (!ion_attached)
    {
        CACE_LOG_WARNING("ION not attached, cannot get production-rate");
        refda_edd_prod_ctx_set_result_move(ctx, &result);
        return;
    }

    Sdr sdr = getIonsdr();
    Object iondbObj = getIonDbObject();

    if (sdr && iondbObj)
    {
        IonDB iondb;
        CHKVOID(sdr_begin_xn(sdr));
        sdr_read(sdr, (char *)&iondb, iondbObj, sizeof(IonDB));
        sdr_exit_xn(sdr);

        cace_ari_set_uvast(&result, (uint64_t)iondb.productionRate);
    }

    refda_edd_prod_ctx_set_result_move(ctx, &result);
}

/*
 * EDD: consumption-rate
 * Returns the rate of data delivery to local apps in bytes/sec
 */
static void refda_adm_ion_admin_edd_consumption_rate(refda_edd_prod_ctx_t *ctx)
{
    cace_ari_t result = CACE_ARI_INIT_UNDEFINED;

    if (!ion_attached)
    {
        CACE_LOG_WARNING("ION not attached, cannot get consumption-rate");
        refda_edd_prod_ctx_set_result_move(ctx, &result);
        return;
    }

    Sdr sdr = getIonsdr();
    Object iondbObj = getIonDbObject();

    if (sdr && iondbObj)
    {
        IonDB iondb;
        CHKVOID(sdr_begin_xn(sdr));
        sdr_read(sdr, (char *)&iondb, iondbObj, sizeof(IonDB));
        sdr_exit_xn(sdr);

        cace_ari_set_uvast(&result, (uint64_t)iondb.consumptionRate);
    }

    refda_edd_prod_ctx_set_result_move(ctx, &result);
}

/*
 * EDD: inbound-heap-occupancy-limit
 * Returns the max SDR heap space for inbound ZCOs in bytes
 */
static void refda_adm_ion_admin_edd_inbound_heap_limit(refda_edd_prod_ctx_t *ctx)
{
    cace_ari_t result = CACE_ARI_INIT_UNDEFINED;

    if (!ion_attached)
    {
        CACE_LOG_WARNING("ION not attached, cannot get inbound-heap-limit");
        refda_edd_prod_ctx_set_result_move(ctx, &result);
        return;
    }

    Sdr sdr = getIonsdr();
    if (sdr)
    {
        vast limit = zco_get_max_heap_occupancy(sdr, ZcoInbound);
        cace_ari_set_vast(&result, limit);
    }

    refda_edd_prod_ctx_set_result_move(ctx, &result);
}

/*
 * EDD: outbound-heap-occupancy-limit
 * Returns the max SDR heap space for outbound ZCOs in bytes
 */
static void refda_adm_ion_admin_edd_outbound_heap_limit(refda_edd_prod_ctx_t *ctx)
{
    cace_ari_t result = CACE_ARI_INIT_UNDEFINED;

    if (!ion_attached)
    {
        CACE_LOG_WARNING("ION not attached, cannot get outbound-heap-limit");
        refda_edd_prod_ctx_set_result_move(ctx, &result);
        return;
    }

    Sdr sdr = getIonsdr();
    if (sdr)
    {
        vast limit = zco_get_max_heap_occupancy(sdr, ZcoOutbound);
        cace_ari_set_vast(&result, limit);
    }

    refda_edd_prod_ctx_set_result_move(ctx, &result);
}

/*
 * EDD: inbound-file-system-occupancy-limit
 * Returns the max file system space for inbound ZCOs in bytes
 */
static void refda_adm_ion_admin_edd_inbound_fs_limit(refda_edd_prod_ctx_t *ctx)
{
    cace_ari_t result = CACE_ARI_INIT_UNDEFINED;

    if (!ion_attached)
    {
        CACE_LOG_WARNING("ION not attached, cannot get inbound-fs-limit");
        refda_edd_prod_ctx_set_result_move(ctx, &result);
        return;
    }

    Sdr sdr = getIonsdr();
    if (sdr)
    {
        vast limit = zco_get_max_file_occupancy(sdr, ZcoInbound);
        cace_ari_set_vast(&result, limit);
    }

    refda_edd_prod_ctx_set_result_move(ctx, &result);
}

/*
 * EDD: outbound-file-system-occupancy-limit
 * Returns the max file system space for outbound ZCOs in bytes
 */
static void refda_adm_ion_admin_edd_outbound_fs_limit(refda_edd_prod_ctx_t *ctx)
{
    cace_ari_t result = CACE_ARI_INIT_UNDEFINED;

    if (!ion_attached)
    {
        CACE_LOG_WARNING("ION not attached, cannot get outbound-fs-limit");
        refda_edd_prod_ctx_set_result_move(ctx, &result);
        return;
    }

    Sdr sdr = getIonsdr();
    if (sdr)
    {
        vast limit = zco_get_max_file_occupancy(sdr, ZcoOutbound);
        cace_ari_set_vast(&result, limit);
    }

    refda_edd_prod_ctx_set_result_move(ctx, &result);
}

/*
 * EDD: sdr-heap-size
 * Returns the total SDR heap size in bytes
 */
static void refda_adm_ion_admin_edd_sdr_heap_size(refda_edd_prod_ctx_t *ctx)
{
    cace_ari_t result = CACE_ARI_INIT_UNDEFINED;

    if (!ion_attached)
    {
        CACE_LOG_WARNING("ION not attached, cannot get sdr-heap-size");
        refda_edd_prod_ctx_set_result_move(ctx, &result);
        return;
    }

    Sdr sdr = getIonsdr();
    if (sdr)
    {
        SdrUsageSummary usage;
        sdr_usage(sdr, &usage);
        cace_ari_set_uvast(&result, (uint64_t)usage.sdrSize);
    }

    refda_edd_prod_ctx_set_result_move(ctx, &result);
}

/*
 * EDD: sdr-heap-available
 * Returns the available SDR heap space in bytes
 */
static void refda_adm_ion_admin_edd_sdr_heap_avail(refda_edd_prod_ctx_t *ctx)
{
    cace_ari_t result = CACE_ARI_INIT_UNDEFINED;

    if (!ion_attached)
    {
        CACE_LOG_WARNING("ION not attached, cannot get sdr-heap-avail");
        refda_edd_prod_ctx_set_result_move(ctx, &result);
        return;
    }

    Sdr sdr = getIonsdr();
    if (sdr)
    {
        SdrUsageSummary usage;
        sdr_usage(sdr, &usage);
        /* Available = total - (small + large allocated) */
        size_t used = usage.smallPoolAllocated + usage.largePoolAllocated;
        size_t avail = (usage.sdrSize > used) ? (usage.sdrSize - used) : 0;
        cace_ari_set_uvast(&result, (uint64_t)avail);
    }

    refda_edd_prod_ctx_set_result_move(ctx, &result);
}

/*
 * Helper macro to register an EDD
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
 * ADM Initialization
 */
int refda_adm_jpl_ion_admin_init(refda_agent_t *agent)
{
    CHKERR1(agent);
    CACE_LOG_DEBUG("Registering ADM: jpl-ion-admin");
    REFDA_AGENT_LOCK(agent, REFDA_AGENT_ERR_LOCK_FAILED);

    /* Attempt to attach to ION if not already attached */
    if (!ion_attached)
    {
        if (ionAttach() == 0)
        {
            ion_attached = 1;
            CACE_LOG_INFO("Successfully attached to ION for statistics collection");
        }
        else
        {
            CACE_LOG_WARNING("Failed to attach to ION - ION statistics will not be available");
        }
    }

    /* Create namespace: organization "jpl", model "ion-admin" */
    cace_amm_obj_ns_t *adm = cace_amm_obj_store_add_ns(
        &(agent->objs),
        cace_amm_idseg_ref_withenum("jpl", 2),
        cace_amm_idseg_ref_withenum("ion-admin", REFDA_ADM_JPL_ION_ADMIN_ENUM_ADM),
        "2025-01-29");

    if (adm)
    {
        /* Register all EDDs */
        REGISTER_EDD(adm, "node-number",
                     REFDA_ADM_JPL_ION_ADMIN_ENUM_OBJID_EDD_NODE_NUMBER,
                     CACE_ARI_TYPE_UVAST,
                     refda_adm_ion_admin_edd_node_number);

        REGISTER_EDD(adm, "version",
                     REFDA_ADM_JPL_ION_ADMIN_ENUM_OBJID_EDD_VERSION,
                     CACE_ARI_TYPE_TEXTSTR,
                     refda_adm_ion_admin_edd_version);

        REGISTER_EDD(adm, "clock-error",
                     REFDA_ADM_JPL_ION_ADMIN_ENUM_OBJID_EDD_CLOCK_ERROR,
                     CACE_ARI_TYPE_UINT,
                     refda_adm_ion_admin_edd_clock_error);

        REGISTER_EDD(adm, "clock-sync",
                     REFDA_ADM_JPL_ION_ADMIN_ENUM_OBJID_EDD_CLOCK_SYNC,
                     CACE_ARI_TYPE_BOOL,
                     refda_adm_ion_admin_edd_clock_sync);

        REGISTER_EDD(adm, "production-rate",
                     REFDA_ADM_JPL_ION_ADMIN_ENUM_OBJID_EDD_PRODUCTION_RATE,
                     CACE_ARI_TYPE_UVAST,
                     refda_adm_ion_admin_edd_production_rate);

        REGISTER_EDD(adm, "consumption-rate",
                     REFDA_ADM_JPL_ION_ADMIN_ENUM_OBJID_EDD_CONSUMPTION_RATE,
                     CACE_ARI_TYPE_UVAST,
                     refda_adm_ion_admin_edd_consumption_rate);

        REGISTER_EDD(adm, "inbound-heap-occupancy-limit",
                     REFDA_ADM_JPL_ION_ADMIN_ENUM_OBJID_EDD_INBOUND_HEAP_LIMIT,
                     CACE_ARI_TYPE_VAST,
                     refda_adm_ion_admin_edd_inbound_heap_limit);

        REGISTER_EDD(adm, "outbound-heap-occupancy-limit",
                     REFDA_ADM_JPL_ION_ADMIN_ENUM_OBJID_EDD_OUTBOUND_HEAP_LIMIT,
                     CACE_ARI_TYPE_VAST,
                     refda_adm_ion_admin_edd_outbound_heap_limit);

        REGISTER_EDD(adm, "inbound-file-system-occupancy-limit",
                     REFDA_ADM_JPL_ION_ADMIN_ENUM_OBJID_EDD_INBOUND_FS_LIMIT,
                     CACE_ARI_TYPE_VAST,
                     refda_adm_ion_admin_edd_inbound_fs_limit);

        REGISTER_EDD(adm, "outbound-file-system-occupancy-limit",
                     REFDA_ADM_JPL_ION_ADMIN_ENUM_OBJID_EDD_OUTBOUND_FS_LIMIT,
                     CACE_ARI_TYPE_VAST,
                     refda_adm_ion_admin_edd_outbound_fs_limit);

        REGISTER_EDD(adm, "sdr-heap-size",
                     REFDA_ADM_JPL_ION_ADMIN_ENUM_OBJID_EDD_SDR_HEAP_SIZE,
                     CACE_ARI_TYPE_UVAST,
                     refda_adm_ion_admin_edd_sdr_heap_size);

        REGISTER_EDD(adm, "sdr-heap-available",
                     REFDA_ADM_JPL_ION_ADMIN_ENUM_OBJID_EDD_SDR_HEAP_AVAIL,
                     CACE_ARI_TYPE_UVAST,
                     refda_adm_ion_admin_edd_sdr_heap_avail);
    }

    REFDA_AGENT_UNLOCK(agent, REFDA_AGENT_ERR_LOCK_FAILED);
    return 0;
}

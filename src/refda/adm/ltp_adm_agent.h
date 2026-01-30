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
 * This is the header for the implementation of the
 * ADM module "jpl-ltp-agent" for the C-language reference DA.
 * This ADM provides access to LTP span statistics.
 *
 * NOTE: This ADM requires ION/LTP libraries to be linked and ION daemon
 * to be running. The agent attaches to LTP via ltpAttach() for data
 * collection but uses a separate transport (e.g., Unix sockets) for
 * AMP messaging.
 */

#ifndef REFDA_ADM_LTP_ADM_AGENT_H_
#define REFDA_ADM_LTP_ADM_AGENT_H_

#include "refda/agent.h"
#include <cace/util/defs.h>

#ifdef __cplusplus
extern "C" {
#endif

/// Enumeration of the ADM itself (using 100+ range for custom ADMs)
#define REFDA_ADM_JPL_LTP_AGENT_ENUM_ADM 101

/*
 * Enumerations for EDD objects (parameterized by engine ID)
 */
/// For ./EDD/heap-bytes-reserved - LTP heap bytes reserved
#define REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_HEAP_RESERVED 0
/// For ./EDD/heap-bytes-occupied - LTP heap bytes occupied
#define REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_HEAP_OCCUPIED 1

/*
 * Parameterized EDDs (take engine-id as parameter)
 */
/// For ./EDD/span-remote-engine-nbr(engine-id)
#define REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_REMOTE_ENGINE 2
/// For ./EDD/span-cur-export-sessions(engine-id)
#define REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_CUR_EXPORT_SESS 3
/// For ./EDD/span-cur-outbound-segments(engine-id)
#define REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_CUR_OUT_SEG 4
/// For ./EDD/span-cur-import-sessions(engine-id)
#define REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_CUR_IMPORT_SESS 5
/// For ./EDD/span-cur-inbound-segments(engine-id)
#define REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_CUR_IN_SEG 6
/// For ./EDD/span-last-reset-time(engine-id)
#define REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_RESET_TIME 7
/// For ./EDD/span-out-seg-queued-count(engine-id)
#define REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_OUT_SEG_Q_CNT 8
/// For ./EDD/span-out-seg-queued-bytes(engine-id)
#define REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_OUT_SEG_Q_BYTES 9
/// For ./EDD/span-out-ckpt-xmit-count(engine-id)
#define REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_OUT_CKPT_XMIT 10
/// For ./EDD/span-out-pos-ack-recv-count(engine-id)
#define REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_OUT_POS_ACK 11
/// For ./EDD/span-out-neg-ack-recv-count(engine-id)
#define REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_OUT_NEG_ACK 12
/// For ./EDD/span-out-cancel-recv-count(engine-id)
#define REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_OUT_CANCEL_RECV 13
/// For ./EDD/span-out-complete-count(engine-id)
#define REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_OUT_COMPLETE 14
/// For ./EDD/span-in-seg-recv-red-count(engine-id)
#define REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_IN_RED_CNT 15
/// For ./EDD/span-in-seg-recv-red-bytes(engine-id)
#define REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_IN_RED_BYTES 16
/// For ./EDD/span-in-seg-recv-green-count(engine-id)
#define REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_IN_GREEN_CNT 17
/// For ./EDD/span-in-seg-recv-green-bytes(engine-id)
#define REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_IN_GREEN_BYTES 18
/// For ./EDD/span-in-complete-count(engine-id)
#define REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_SPAN_IN_COMPLETE 19

/*
 * Table: engine-list - List of known remote engine IDs
 */
#define REFDA_ADM_JPL_LTP_AGENT_ENUM_OBJID_EDD_ENGINE_LIST 20

/** Initializer for the ADM module jpl-ltp-agent.
 * @param[in,out] agent The agent to register this namespace and its
 * objects within.
 * @return Zero upon success.
 */
int refda_adm_jpl_ltp_agent_init(refda_agent_t *agent);

#ifdef __cplusplus
}
#endif

#endif /* REFDA_ADM_LTP_ADM_AGENT_H_ */

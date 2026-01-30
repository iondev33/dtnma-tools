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
 * ADM module "jpl-ion-admin" for the C-language reference DA.
 * This ADM provides access to ION node statistics and configuration.
 *
 * NOTE: This ADM requires ION libraries to be linked and ION daemon
 * to be running. The agent attaches to ION via ionAttach() for data
 * collection but uses a separate transport (e.g., Unix sockets) for
 * AMP messaging.
 */

#ifndef REFDA_ADM_ION_ADM_ADMIN_H_
#define REFDA_ADM_ION_ADM_ADMIN_H_

#include "refda/agent.h"
#include <cace/util/defs.h>

#ifdef __cplusplus
extern "C" {
#endif

/// Enumeration of the ADM itself (using 100+ range for custom ADMs)
#define REFDA_ADM_JPL_ION_ADMIN_ENUM_ADM 100

/*
 * Enumerations for EDD objects
 */
/// For ./EDD/node-number - ION node's CBHE identifier
#define REFDA_ADM_JPL_ION_ADMIN_ENUM_OBJID_EDD_NODE_NUMBER 0
/// For ./EDD/version - ION version string
#define REFDA_ADM_JPL_ION_ADMIN_ENUM_OBJID_EDD_VERSION 1
/// For ./EDD/clock-error - Max clock error in seconds
#define REFDA_ADM_JPL_ION_ADMIN_ENUM_OBJID_EDD_CLOCK_ERROR 2
/// For ./EDD/clock-sync - Whether clock is synchronized
#define REFDA_ADM_JPL_ION_ADMIN_ENUM_OBJID_EDD_CLOCK_SYNC 3
/// For ./EDD/production-rate - Rate of local data production (bytes/sec)
#define REFDA_ADM_JPL_ION_ADMIN_ENUM_OBJID_EDD_PRODUCTION_RATE 4
/// For ./EDD/consumption-rate - Rate of data delivery to local apps (bytes/sec)
#define REFDA_ADM_JPL_ION_ADMIN_ENUM_OBJID_EDD_CONSUMPTION_RATE 5
/// For ./EDD/inbound-heap-occupancy-limit - Max SDR heap for inbound ZCOs
#define REFDA_ADM_JPL_ION_ADMIN_ENUM_OBJID_EDD_INBOUND_HEAP_LIMIT 6
/// For ./EDD/outbound-heap-occupancy-limit - Max SDR heap for outbound ZCOs
#define REFDA_ADM_JPL_ION_ADMIN_ENUM_OBJID_EDD_OUTBOUND_HEAP_LIMIT 7
/// For ./EDD/inbound-file-system-occupancy-limit - Max file space for inbound ZCOs
#define REFDA_ADM_JPL_ION_ADMIN_ENUM_OBJID_EDD_INBOUND_FS_LIMIT 8
/// For ./EDD/outbound-file-system-occupancy-limit - Max file space for outbound ZCOs
#define REFDA_ADM_JPL_ION_ADMIN_ENUM_OBJID_EDD_OUTBOUND_FS_LIMIT 9
/// For ./EDD/sdr-heap-size - Total SDR heap size
#define REFDA_ADM_JPL_ION_ADMIN_ENUM_OBJID_EDD_SDR_HEAP_SIZE 10
/// For ./EDD/sdr-heap-available - Available SDR heap space
#define REFDA_ADM_JPL_ION_ADMIN_ENUM_OBJID_EDD_SDR_HEAP_AVAIL 11

/** Initializer for the ADM module jpl-ion-admin.
 * @param[in,out] agent The agent to register this namespace and its
 * objects within.
 * @return Zero upon success.
 */
int refda_adm_jpl_ion_admin_init(refda_agent_t *agent);

/** Check if ION is attached and available.
 * @return Non-zero if ION is attached and ready.
 */
int refda_adm_ion_is_attached(void);

#ifdef __cplusplus
}
#endif

#endif /* REFDA_ADM_ION_ADM_ADMIN_H_ */

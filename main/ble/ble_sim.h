#pragma once
#include <stdbool.h>
#include "host/ble_hs.h"
#include "ble/device_parser.h" 

#define PROFILE_ADV_FILE    "adv.json"

esp_err_t load_ble_device_for_simulation(const char *device_id);
void unload_ble_device_for_simulation(void);

void ble_adv_set_free(ble_adv_set_t *set);

cJSON *ble_adv_set_to_json(void);

// Redraw the panel MAC bar unless the manifest set show_adv_address false. Not sent to the sim canvas.
void        ble_sim_refresh_adv_address(const ble_adv_instance_t *inst);

// needed by lua to enable/disable advertising profile
// Configure the NimBLE advertising set and address. Does not load payload or start.
// Returns 0 on success (including already configured / already advertising), else the NimBLE rc.
int         ble_adv_instance_configure(ble_adv_instance_t *inst);
esp_err_t   ble_adv_instance_start(ble_adv_instance_t *inst);

// Apply controller CSA from running profiles, plus include when it is about to start.
// 0 on success or when the selection is unchanged. NimBLE rc if the vendor command fails.
int         ble_sim_sync_csa(const ble_adv_instance_t *include);

/**
 * Update the simulated GATT characteristic value in RAM (char_context_t) and
 * queue a notify or indication for centrals that have subscribed. Each call
 * snapshots its own payload. Indications are sent one at a time after the
 * central confirms. Does not re-run Lua on_write handlers.
 *
 * @param val_handle   Registered characteristic value handle
 * @param data         New value bytes (may be NULL if data_len == 0)
 * @param data_len     Length of data
 * @return             0 on success, BLE_HS_ENOENT if unknown handle / no server,
 *                     BLE_HS_ENOMEM on realloc failure or when 16 payloads are
 *                     already waiting, BLE_HS_EINVAL if data_len > 0 but data
 *                     is NULL
 */
int ble_sim_chr_update_value_and_notify(uint16_t val_handle,
                                        const uint8_t *data,
                                        uint16_t data_len);

// Drop queued notifies and subscription records. Call on disconnect and failed connect.
void ble_sim_txq_reset(void);

// Record CCCD state, including restore-on-reconnect (reason 3). Both flags clear frees the record.
void ble_sim_txq_on_subscribe(uint16_t attr_handle, bool notify, bool indicate);

// Indication finished (confirmation, error, or timeout). Status 0 and notifications are ignored.
void ble_sim_txq_on_notify_tx(int status, bool indication);
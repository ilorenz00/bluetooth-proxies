#pragma once
// Accept data from a BLE client only over a link that was authenticated with
// MITM protection (passkey pairing or a bond created by one). is_paired() alone
// is also true for "Just Works" pairing, which a device spoofing the MAC could use.
#include <vector>
#include "esphome/components/ble_client/automation.h"

namespace ble_auth_guard {

class MitmGuard : public esphome::ble_client::BLEClientServicelessNode {
 public:
  explicit MitmGuard(esphome::ble_client::BLEClient *client) : client_(client) {
    client->register_ble_node(this);
  }
  esphome::ble_client::BLEClient *client() const { return this->client_; }
  bool mitm() const { return this->mitm_; }

  void gap_event_handler(esp_gap_ble_cb_event_t event, esp_ble_gap_cb_param_t *param) override {
    if (event != ESP_GAP_BLE_AUTH_CMPL_EVT || !this->client_->check_addr(param->ble_security.auth_cmpl.bd_addr))
      return;
    const auto &a = param->ble_security.auth_cmpl;
    this->mitm_ = a.success && (a.auth_mode & ESP_LE_AUTH_REQ_MITM);
    if (a.success && !this->mitm_)
      ESP_LOGW("ble_auth_guard", "Link encrypted without MITM protection (auth mode %d), data will be ignored",
               a.auth_mode);
  }

 protected:
  void on_gattc_event(esp_gattc_cb_event_t event, esp_gatt_if_t, esp_ble_gattc_cb_param_t *) override {
    if (event == ESP_GATTC_DISCONNECT_EVT || event == ESP_GATTC_CLOSE_EVT)
      this->mitm_ = false;
  }

  esphome::ble_client::BLEClient *client_;
  bool mitm_{false};
};

// Call once per client at boot; later calls return the same guard.
inline MitmGuard *guard_for(esphome::ble_client::BLEClient *client) {
  static std::vector<MitmGuard *> guards;
  for (auto *g : guards)
    if (g->client() == client)
      return g;
  auto *g = new MitmGuard(client);
  guards.push_back(g);
  return g;
}

// Paired in this connection and authenticated with MITM protection.
inline bool secure(esphome::ble_client::BLEClient *client) {
  return client->is_paired() && guard_for(client)->mitm();
}

}  // namespace ble_auth_guard

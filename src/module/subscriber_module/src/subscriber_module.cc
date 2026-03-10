// Copyright (c) 2024, HelloWorld Example
// All rights reserved.

#pragma once

#include <string>

#include "aimrt_module_cpp_interface/module_base.h"

namespace hello_world_aimrt::subscriber_module {

/**
 * @brief SubscriberModule
 *
 * Module này đóng vai trò Subscriber trong ví dụ HelloWorld.
 * Nó đăng ký lắng nghe topic /hello_world và in ra dữ liệu nhận được,
 * tương tự như control_module subscribe /joint_states và /imu/data.
 *
 * Vòng đời (lifecycle):
 *   Initialize() → Start() → [callback được gọi khi có message] → Shutdown()
 *
 * Không cần thread riêng: callback được AimRT gọi trong executor thread
 * được cấu hình trong hello_world_cfg.yaml.
 */
class SubscriberModule : public aimrt::ModuleBase {
 public:
  SubscriberModule() = default;
  ~SubscriberModule() override = default;

  aimrt::ModuleInfo Info() const override {
    return {.name = "SubscriberModule"};
  }

  bool Initialize(aimrt::CoreRef core) override;
  bool Start() override;
  void Shutdown() override;

 private:
  aimrt::CoreRef core_;

  // Tên topic được subscribe, đọc từ config
  std::string sub_topic_name_;
};

}  // namespace hello_world_aimrt::subscriber_module
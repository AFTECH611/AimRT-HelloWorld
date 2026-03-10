// Copyright (c) 2024, HelloWorld Example
// All rights reserved.

#pragma once

#include <atomic>
#include <future>
#include <memory>
#include <string>

#include "aimrt_module_cpp_interface/module_base.h"

namespace hello_world_aimrt::publisher_module {

/**
 * @brief PublisherModule
 *
 * Module này đóng vai trò Publisher trong ví dụ HelloWorld.
 * Nó định kỳ publish một message HelloWorldMsg lên topic /hello_world,
 * tương tự như cách joy_stick_module publish lệnh điều khiển.
 *
 * Vòng đời (lifecycle):
 *   Initialize() → Start() → [MainLoop chạy trong thread riêng] → Shutdown()
 */
class PublisherModule : public aimrt::ModuleBase {
 public:
  PublisherModule() = default;
  ~PublisherModule() override = default;

  // Trả về thông tin module cho AimRT framework
  aimrt::ModuleInfo Info() const override {
    return {.name = "PublisherModule"};
  }

  // Được gọi bởi AimRT khi khởi tạo: đọc config, đăng ký publisher
  bool Initialize(aimrt::CoreRef core) override;

  // Được gọi bởi AimRT khi bắt đầu: khởi động vòng lặp publish
  bool Start() override;

  // Được gọi bởi AimRT khi dừng: thoát vòng lặp an toàn
  void Shutdown() override;

 private:
  // Vòng lặp chính chạy trong executor thread
  void MainLoop();

 private:
  aimrt::CoreRef core_;

  // AimRT executor để chạy MainLoop trong thread riêng
  aimrt::executor::ExecutorRef executor_;

  // AimRT channel publisher handle
  aimrt::channel::PublisherRef publisher_;

  // Topic name đọc từ config file
  std::string pub_topic_name_;

  // Tần số publish (Hz), đọc từ config
  uint32_t freq_ = 1;

  // Flag điều khiển vòng lặp chính
  std::atomic<bool> run_flag_{true};

  // Promise/future để chờ MainLoop kết thúc an toàn khi Shutdown
  std::promise<void> stop_sig_;
};

}  // namespace hello_world_aimrt::publisher_module
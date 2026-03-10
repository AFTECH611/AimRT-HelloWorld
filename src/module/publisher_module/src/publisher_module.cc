// Copyright (c) 2024, HelloWorld Example
// All rights reserved.

#include "publisher_module/publisher_module.h"

#include <chrono>
#include <thread>

#include <yaml-cpp/yaml.h>

// AimRT channel interface (protobuf backend)
#include "aimrt_module_protobuf_interface/channel/protobuf_channel.h"

// Generated protobuf message
#include "hello_proto/hello_proto.pb.h"

namespace hello_world_aimrt::publisher_module {

bool PublisherModule::Initialize(aimrt::CoreRef core) {
  // 1. Lưu lại core handle — đây là cổng vào mọi dịch vụ của AimRT
  core_ = core;

  try {
    // 2. Đọc file config YAML được khai báo trong x1_cfg.yaml -> modules section
    auto file_path = core_.GetConfigurator().GetConfigFilePath();
    if (!file_path.empty()) {
      YAML::Node cfg_node = YAML::LoadFile(file_path.data());
      freq_          = cfg_node["freq"].as<uint32_t>();
      pub_topic_name_ = cfg_node["pub_hello_topic"].as<std::string>();
    }

    // 3. Lấy executor để chạy MainLoop trong thread riêng
    //    Tên executor phải khớp với khai báo trong cfg/hello_world_cfg.yaml
    executor_ = core_.GetExecutorManager().GetExecutor("publisher_thread");
    AIMRT_CHECK_ERROR_THROW(executor_, "Can not get executor 'publisher_thread'.");

    // 4. Đăng ký publisher trên channel
    //    - GetPublisher() → lấy handle cho topic
    //    - RegisterPublishType<T>() → báo cho AimRT biết kiểu message sẽ dùng
    publisher_ = core_.GetChannelHandle().GetPublisher(pub_topic_name_);
    aimrt::channel::RegisterPublishType<hello_world_aimrt::hello_proto::HelloWorldMsg>(publisher_);

    AIMRT_INFO("PublisherModule Init succeeded. topic='{}', freq={}Hz",
               pub_topic_name_, freq_);
    return true;
  } catch (const std::exception& e) {
    AIMRT_ERROR("PublisherModule Init failed: {}", e.what());
    return false;
  }
}

bool PublisherModule::Start() {
  // Đẩy MainLoop vào executor để chạy bất đồng bộ
  executor_.Execute([this]() { MainLoop(); });

  AIMRT_INFO("PublisherModule Start succeeded.");
  return true;
}

void PublisherModule::Shutdown() {
  // Báo cho MainLoop dừng lại
  run_flag_.store(false);

  // Chờ MainLoop thực sự thoát ra trước khi Shutdown hoàn tất
  stop_sig_.get_future().wait();

  AIMRT_INFO("PublisherModule Shutdown succeeded.");
}

void PublisherModule::MainLoop() {
  hello_world_aimrt::hello_proto::HelloWorldMsg msg;
  uint64_t seq = 0;

  while (run_flag_.load()) {
    // Điền dữ liệu vào message
    msg.set_message("Hello World!");
    msg.set_seq(seq++);

    // Publish message lên topic — AimRT sẽ dispatch tới tất cả Subscriber
    aimrt::channel::Publish<hello_world_aimrt::hello_proto::HelloWorldMsg>(publisher_, msg);

    AIMRT_INFO("[Publisher] Published seq={} message='{}'", msg.seq(), msg.message());

    // Ngủ theo tần số được cấu hình
    std::this_thread::sleep_for(std::chrono::milliseconds(1000 / freq_));
  }

  // Báo hiệu Shutdown() có thể tiếp tục
  stop_sig_.set_value();
}

}  // namespace hello_world_aimrt::publisher_module
// Copyright (c) 2024, HelloWorld Example
// All rights reserved.

// AimRT C interface dùng để đăng ký pkg
#include "aimrt_pkg_c_interface/pkg_main.h"

// Các module sẽ được đóng gói vào pkg này
#include "publisher_module/publisher_module.h"
#include "subscriber_module/subscriber_module.h"

// ============================================================
// Đây là entry point của pkg — AimRT runtime sẽ gọi
// AimRTDynlibGetModuleNum() và AimRTDynlibGetModuleStaticCreator()
// để khám phá và khởi tạo các module trong .so này.
//
// Pattern này giống hệt x1_infer: tất cả module (control, dcu, joy, sim)
// được đóng gói vào 1 pkg duy nhất.
// ============================================================

static aimrt::ModuleBase* GetPublisherModule() {
  static hello_world_aimrt::publisher_module::PublisherModule instance;
  return &instance;
}

static aimrt::ModuleBase* GetSubscriberModule() {
  static hello_world_aimrt::subscriber_module::SubscriberModule instance;
  return &instance;
}

// Danh sách các module creator — AimRT đọc mảng này qua C interface
static aimrt::AimRTDynlibModuleCreatorArray module_creators{
    .num_module = 2,
    .module_creator_array = {GetPublisherModule, GetSubscriberModule},
};

// Hàm được AimRT runtime gọi để lấy số lượng module
extern "C" size_t AimRTDynlibGetModuleNum() {
  return module_creators.num_module;
}

// Hàm được AimRT runtime gọi để lấy từng module creator
extern "C" aimrt::AimRTModuleCreatorFunc AimRTDynlibGetModuleStaticCreator(size_t idx) {
  return module_creators.module_creator_array[idx];
}
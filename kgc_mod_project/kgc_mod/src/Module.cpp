// Zygisk entry. Loaded into every app process; acts only in the target package.
// No hooks and no patches are installed, so there is nothing to roll back. The library is never
// unloaded in the target process because the worker thread keeps running.
#include <jni.h>

#include <cstring>

#include "Controller.hpp"
#include "KgcBuild176_0_02.hpp"
#include "zygisk.hpp"

namespace {

class KgcModule : public zygisk::ModuleBase {
public:
    void onLoad(zygisk::Api* api, JNIEnv* env) override {
        api_ = api;
        env_ = env;
    }

    void preAppSpecialize(zygisk::AppSpecializeArgs* args) override {
        const char* name = args->nice_name ? env_->GetStringUTFChars(args->nice_name, nullptr) : nullptr;
        isTarget_ = name && std::strcmp(name, kgc::build176_0_02::kPackage) == 0;
        if (name) env_->ReleaseStringUTFChars(args->nice_name, name);
        if (!isTarget_) api_->setOption(zygisk::Option::DLCLOSE_MODULE_LIBRARY);
    }

    void postAppSpecialize(const zygisk::AppSpecializeArgs*) override {
        if (isTarget_) kgc::StartWorker();
    }

private:
    zygisk::Api* api_ = nullptr;
    JNIEnv* env_ = nullptr;
    bool isTarget_ = false;
};

}  // namespace

REGISTER_ZYGISK_MODULE(KgcModule)

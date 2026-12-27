// Android capture devices: AAudio only.
#include "core/audio/capture.h"
#include "core/audio/capture_backends.h"

namespace audio::detail {

std::vector<CaptureDeviceInfo> platform_devices()
{
    std::vector<CaptureDeviceInfo> out;
    for (auto & d : enumerate_aaudio()) out.push_back(std::move(d));
    return out;
}

std::unique_ptr<CaptureBackend> platform_capture(const CaptureDeviceInfo & dev)
{
    switch (dev.kind) {
        case BackendKind::Aaudio: return make_aaudio(dev.id);
        default: return nullptr;
    }
}

} // namespace audio::detail

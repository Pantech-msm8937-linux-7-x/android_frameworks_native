/*
 * Copyright 2026 The LineageOS Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef SF_SKIAVKRENDERENGINE_H_
#define SF_SKIAVKRENDERENGINE_H_

#include <memory>
#include <string>

#include "SkiaGLRenderEngine.h"

namespace android {
namespace renderengine {
namespace skia {

// The Skia RenderEngine drawing through Vulkan, after the SkiaVkRenderEngine
// of Android 14: SkiaGLRenderEngine does the drawing, this class provides the
// Skia contexts and the synchronization.
class SkiaVkRenderEngine : public SkiaGLRenderEngine {
public:
    // Returns nullptr if the Vulkan implementation cannot back the RenderEngine.
    static std::unique_ptr<SkiaVkRenderEngine> create(const RenderEngineCreationArgs& args);
    // Whether the Vulkan implementation can back the RenderEngine
    static bool canSupport();
    explicit SkiaVkRenderEngine(const RenderEngineCreationArgs& args);
    ~SkiaVkRenderEngine() override;

    int getContextPriority() override;
    bool supportsProtectedContent() const override;
    void useProtectedContext(bool useProtectedContext) override;

protected:
    base::unique_fd flush() override;
    bool waitGpuFence(base::borrowed_fd fenceFd) override;
    void appendBackendSpecificInfoToDump(std::string& result) override;
};

} // namespace skia
} // namespace renderengine
} // namespace android

#endif // SF_SKIAVKRENDERENGINE_H_

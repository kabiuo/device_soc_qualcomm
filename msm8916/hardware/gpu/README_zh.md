# msm8916 GPU 用户态驱动（Mesa 22.2.4 / freedreno）

本目录预置 wt86528（MSM8916 / Adreno 3xx）使用的 Mesa 用户态 GL/EGL 库。

## 预置库来源

- 源码：`third_party/mesa3d` 历史提交 `9289709c222^`（Mesa 22.2.4，含
  OHOS 通用 DRI EGL 平台 `platform_ohos.c`；该版本支持按 DRM render node
  加载通用 DRI 驱动，不同于 25.0.1 中仅支持 zink kopper 的实现）。
- 构建配置（OHOS arm64 交叉编译）：

```sh
meson setup build-ohos . \
  -Dplatforms=ohos -Degl-native-platform=ohos -Ddri-drivers= \
  -Dgallium-drivers=freedreno -Dvulkan-drivers= -Dgbm=disabled \
  -Degl=enabled -Dgles1=enabled -Dgles2=enabled \
  -Dcpp_rtti=false -Dglx=disabled -Dtools= \
  -Ddri-search-path=/system/lib64 -Dbuildtype=release -Dglvnd=false \
  --cross-file=cross_file --prefix=<install-prefix>
ninja -C build-ohos
```

- 交叉编译工具链使用 `prebuilts/clang/ohos/linux-x86_64/llvm` 与
  `out/wt86528/obj/third_party/musl` sysroot；生成的
  `libEGL.so.1.0.0`、`libGLESv1_CM.so.1.1.0`、`libGLESv2.so.2.0.0`、
  `libglapi.so.0.0.0`、`libgallium_dri.so` 经 `llvm-strip --strip-unneeded`
  裁剪后放入 `prebuilts/arm64/`。
- 预置的 `libEGL.so.1.0.0` 已包含对 Mesa 22.2.4
  `src/egl/drivers/dri2/platform_ohos.h` 的修正：原 `ANativeWindow_release()`
  误调用 `NativeObjectReference()`，会在每次 EGLSurface 创建/销毁时泄漏一个
  `OHNativeWindow` 引用；已改为 `NativeObjectUnreference()` 并重新编译预置库，
  补丁归档为 `vendor/lenovo/wt86528/patchs/mesa22_platform_ohos_anativewindow_release.patch`。
- `libgallium_dri.so` 同时以 `msm_dri.so` 软链接暴露；内核 DRM 驱动名为
  `msm`，Mesa loader 通过 `/dev/dri/renderD128` 选择 `msm_dri.so`。

## 使用方式

- `BUILD.gn` 将预置库安装到 `/system/lib64`，并建立 `libEGL_impl.so`、
  `libGLESv1_impl.so`、`libGLESv2_impl.so`、`libGLESv3_impl.so`、
  `msm_dri.so` 等软链接；`libEGL.so`/`libGLESv2.so`/`libGLESv3.so` 等对外
  封装库由 `graphic_2d` 的 opengl_wrapper 安装到 `/system/lib64/platformsdk`，
  不能在 `/system/lib64` 下创建同名 `libGLESv3.so` 软链接，否则会遮蔽
  wrapper 并导致 `glEGLImageTargetTexture2DOES` 等符号缺失。
- 不再需要 `LIBGL_ALWAYS_SOFTWARE=1` 或
  `MESA_LOADER_DRIVER_OVERRIDE=virtio_gpu` 软件渲染环境变量。
- 内核侧需要 `msm` DRM 驱动初始化 Adreno GPU，并通过
  `/vendor/firmware/qcom/a300_pm4.fw`、`a300_pfp.fw` 加载固件。

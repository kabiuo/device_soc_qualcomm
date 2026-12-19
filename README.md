> **适配 OpenHarmony 分支**：`OpenHarmony_MobileOS_7.0.2`  
> **该分支最后提交记录（manifest）**：`b21c1592fa97449910393f232cb33e11964c0075`（2026-12-10，`init OpenHarmony_MobileOS_7.0.2`）

# Qualcomm MSM8916 SoC OpenHarmony 7 支持

本仓库是 Qualcomm MSM8916 SoC 在 OpenHarmony 7 上的硬件适配代码，当前用于
Lenovo K31-T3 / A6010（wt86528）设备，对应 OpenHarmony 源码树路径：

```text
device/soc/qualcomm
```

## 仓库内容

- `msm8916/soc.gni`、`msm8916/bundle.json`：MSM8916 SoC 部件定义、依赖与构建入口
- `msm8916/hardware/display/`：基于 DRM/GBM 的 HDI display/composer/gralloc 适配，
  包括 DRM display、图层合成、GBM gralloc、电源状态与背光控制等
- `msm8916/hardware/codec/omx/`：OMX codec stub（当前仅占位，硬件编解码尚未实现）
- `msm8916/hardware/gpu/`：Mesa 22.2.4 freedreno 的 arm64 预置库
  - `libEGL.so.1.0.0`、`libGLESv1_CM.so.1.1.0`、`libGLESv2.so.2.0.0`
  - `libgallium_dri.so`、`libgbm.so.1.0.0`、`libglapi.so.0.0.0`
  - `msm_dri.so -> libgallium_dri.so` 符号链接
  - 说明见 `msm8916/hardware/gpu/README_zh.md`

## 在完整 OpenHarmony 源码树中使用

1. 将本仓库放到 OpenHarmony 源码树的 `device/soc/qualcomm`。
2. 同时准备配套仓库到对应路径：

   | 仓库 | 源码树路径 |
   | --- | --- |
   | [device_board_lenovo_wt86528](https://github.com/kabiuo/device_board_lenovo_wt86528) | `device/board/lenovo/wt86528` |
   | [vendor_lenovo_wt86528](https://github.com/kabiuo/vendor_lenovo_wt86528) | `vendor/lenovo/wt86528` |
   | [kernel_linux_msm8916-6.6](https://github.com/kabiuo/kernel_linux_msm8916-6.6) | `kernel/linux/msm8916-6.6` |

3. 用 `wt86528` 产品配置构建，SoC 部件会由产品配置自动编译安装：

   ```sh
   ./build.sh --product-name wt86528 --target-cpu arm64 --build-type release
   ```

4. 若手动复制预置 GPU 库，请保持文件可执行权限，并保留
   `msm_dri.so -> libgallium_dri.so` 符号链接。

## 说明

- 当前显示路径使用 mainline DRM/MSM + Mesa freedreno（DRI/GBM）。
- GPU 预置库来自 Mesa 22.2.4 适配构建，其许可证遵循对应上游项目；引用或再分发时
  请保留相应许可证与版权说明。
- OMX codec 目前仅为 stub，视频硬件编解码功能尚未完成。
- 配套板级、产品参数和补丁说明见
  [vendor_lenovo_wt86528](https://github.com/kabiuo/vendor_lenovo_wt86528) 中的
  `patchs/README.md`。

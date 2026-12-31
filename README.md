# robot_sim_control_v1

基于 Qt Widgets 和 OpenGL 的机器人模型显示项目，支持导入二进制 STL 和内置 UR5e 模型。

## 构建环境

- 已验证环境：Linux，Qt 6.12.1，GCC 64 位，qmake。
- 安装 Qt Core、Gui、Widgets、OpenGL、OpenGLWidgets 模块，以及对应的 C++ 编译器和构建工具。
- 显卡及驱动需要支持 OpenGL 3.3 Core Profile。
- Qt Creator 是开发工具；只有 Qt Creator 版本相同并不足以保证构建运行，还需要匹配的 Qt 库和有效的桌面 Kit。

## 在新电脑上打开

1. 克隆仓库：

   ```bash
   git clone https://github.com/FAN0909/robot_sim_control_v1.git
   ```

2. 使用 Qt Creator 打开 `robot_sim_control_v1.pro`。
3. 选择本机的 Qt 6.12.1 桌面 Kit，推荐使用独立于源码目录的构建目录。
4. 执行构建并运行。当前 `.pro` 将程序输出到源码目录下的 `bin/release/`，此目录无需提交。
5. 运行后可导入内置 UR5e 模型；手动导入其他 STL 时，需要在新电脑上准备对应文件。

跨操作系统时应安装目标系统对应的 Qt 和编译器，并重新构建。当前仅验证了上述 Linux 环境，其他平台需要实际验证。

## 源码和资源管理

必须提交：

- `robot_sim_control_v1.pro`。
- `main/`、`opengl/`、`logging/` 内的源码、头文件、`.ui` 和 `.pri`。
- `res/` 内的 `.qrc` 和样式文件。
- `robotmodel/` 内的 `.qrc` 和全部 STL 模型。
- `.gitignore` 和本说明。

样式和内置 UR5e 模型通过 Qt 资源系统编译到程序中，构建时需要保留完整的资源目录结构，无需设置本机绝对路径。

不要提交本机 Qt Creator 配置（`.qtcreator/`、`*.pro.user*`）、`bin/`、构建目录、编译生成文件和日志；这些内容已由 `.gitignore` 忽略。新电脑上的 Kit 配置应由 Qt Creator 重新生成。

#首行命令为cmakelist的日志可显示为中文 实测无效。采用简单的英文来提示问题
# if(WIN32)
#     execute_process(COMMAND cmd /c chcp 65001 OUTPUT_QUIET ERROR_QUIET)
# endif()

#说明中文乱码的原因：因为cmakelist存储的格式是utf-8。而窗口显示的格式是gbk。解决方案，不修改，使用英文记录。

# 整个文件的输出可以在10概要输出看到，通过message命令
# ============================================
# 最低 CMake 版本要求：3.19
# 低于此版本会报错，确保能用 Qt6 的现代 API
# ============================================
cmake_minimum_required(VERSION 3.19)
#补充一个message的测试，当前 ${Qt6_VERSION}这个还没有信息赋值
message(STATUS "Qt 123: ${Qt6_VERSION}")
# ============================================
# 项目声明：widget_learn
# LANGUAGES CXX = 只用 C++，不写 C
# ============================================
project(widget_learn LANGUAGES CXX)
# ============================================
# 查找 Qt6 包，要求最低版本 6.5
# COMPONENTS 只加载 Core（事件循环、信号槽）和 Widgets（按钮、窗口等控件）
# 后续加 VTK 时，这里要追加 OpenGLWidgets 等组件，添加
# ============================================
find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets OpenGLWidgets)
# ============================================
# Qt6 现代 CMake 一键初始化
# 隐式完成以下三件事：
#   1. set(CMAKE_AUTOMOC ON)   —— 自动处理 Q_OBJECT 宏（信号槽）
#   2. set(CMAKE_AUTOUIC ON)   —— 自动编译 .ui 文件（生成 ui_xxx.h）
#   3. set(CMAKE_AUTORCC ON)   —— 自动编译 .qrc 资源文件
# 还会自动设置 C++17/20 标准和统一的输出目录
# ============================================
qt_standard_project_setup()
# ============================================
#此处的标准设置还记录了GNUInstallDirs include(GNUInstallDirs) 隐式执行了这个路径的声明
#${CMAKE_INSTALL_BINDIR} 这些变量开始有值
#
# 声明可执行文件（Qt6 专用命令，替代 add_executable）
# WIN32         —— Windows 下不弹出控制台黑框（GUI 程序标配）
# MACOSX_BUNDLE —— macOS 下打包成 .app 格式
# 文件列表中：
#   mainwindow.ui 会被 uic 自动编译成 ui_mainwindow.h
#   mainwindow.h  中的 Q_OBJECT 会被 moc 自动处理
# ============================================

# 此处新增vtk的相关内容
#如果不在系统的path中，就使用set，set是一个赋值命令，设置VTK_DIR这个变量名字是后面的路径
#因为此处直接对应的是vtk的cmake文件层
set(VTK_DIR "D:/kousao/project_env/VTK-9.3.0/VTK-9.3.0/lib/cmake/vtk-9.3")

# find_package的两种机制
# Module 模式：找 FindXXX.cmake
# find_package(OpenSSL)   # CMake 自带了 FindOpenSSL.cmake
#2010年之前的库可以用这种方式找到
# cmake --help-module-list | findstr FindOpenSSL
# FindOpenSSL

# FindVTK.cmake 是老代码，它按 VTK 5/6 时代的目录结构去猜路径

# 配置config模式下的，cmake的搜索优先级设置
# 1. 变量 <PackageName>_DIR  （最高优先级）
# 2. 环境变量 <PackageName>_DIR
# 3. 系统注册表 / 标准安装路径
# 4. PATH 环境变量中的路径
# find_package(VTK REQUIRED) 会进入config的多优先级搜索模式中。
# 新版的vtk使用现在这个方式来组织
find_package(VTK REQUIRED CONFIG)# 可以显示config确定按照什么方式来找
# 在这个路径下，可以看到很多老包的findXXX.cmake的配置，而vtk要找的是vtk-config.cmake 依据这个，我们就可以找到vtk的配置方法
# 这个是默认使用所有vtk的模块，但是真实情况下，如果不完整安装，可能会导致编译失败。因此此处采用conmponents来确定使用哪些必要的插件
find_package(VTK 9.3 REQUIRED COMPONENTS
    CommonCore
    CommonDataModel
    IOGeometry
    IOXML
    RenderingCore
    RenderingOpenGL2
    GUISupportQt
    InteractionStyle
)

# 检查 VTK 是否找到
message(STATUS "VTK Version: ${VTK_VERSION}")
message(STATUS "VTK lib: ${VTK_LIBRARIES}")

qt_add_executable(widget_learn
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
)
# ============================================
# 链接 Qt 库
# PRIVATE 表示这些库只在编译本目标时使用，不暴露给引用本目标的其他目标
# Qt::Core  提供 QObject、QString、信号槽等基础
# Qt::Widgets 提供 QWidget、QPushButton、QMainWindow 等界面控件
# 添加了openGL的显示链接
# ============================================
target_link_libraries(widget_learn
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::OpenGLWidgets          # Qt6 必须显式链接
        ${VTK_LIBRARIES}
)

# ========== VTK 自动初始化 ==========
# 这行必须加，否则运行时报"no override found for vtkRenderWindow"

vtk_module_autoinit(
    TARGETS widget_learn
    MODULES ${VTK_LIBRARIES}
)



# ============================================
# install 命令：定义"安装"时的文件去向
# BUNDLE  DESTINATION .     —— macOS .app 包安装到当前目录
# RUNTIME DESTINATION ...   —— Windows/Linux 可执行文件安装路径
# LIBRARY DESTINATION ...   —— 动态库安装路径
# ${CMAKE_INSTALL_BINDIR} 等变量由 qt_standard_project_setup 自动定义
# ============================================
install(TARGETS widget_learn
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
#STATUS是打印配置信息的 ，此外还有其他关键词如WARNING 和 FATAL_ERROR
message(STATUS "output expect(lib):${CMAKE_INSTALL_LIBDIR}")
# ============================================
# 自动生成部署脚本（Qt6.3+ 新特性）
# 作用：安装时自动调用 windeployqt/macdeployqt，把 Qt6 的 DLL 复制到输出目录
# 这样你打包给同事时，不会缺 Qt6Core.dll 等依赖
# NO_UNSUPPORTED_PLATFORM_ERROR —— 在非主流平台（如某些嵌入式 Linux）上不报错
# ============================================
qt_generate_deploy_app_script(
    TARGET widget_learn
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
# ============================================
# 执行上面生成的部署脚本
# 这是 install 阶段的一步，不是编译阶段
# ============================================
install(SCRIPT ${deploy_script})

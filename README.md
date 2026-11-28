main.cpp: 核心源代码（包含颜色提取逻辑）。

detection_config.h: HSV 阈值参数配置文件。

CMakeLists.txt: 项目构建配置文件。

keyboard.jpg: 原始测试图片。

output_first/: 初始默认参数下的提取结果。

output_second/: 第一次调参后的结果（收紧了 H 阈值）。

output_third/: 第二次调参后的结果（极限压低 S/V 阈值）。

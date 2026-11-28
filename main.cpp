#include "detection_config.h"
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <filesystem>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

int main(int argc, char** argv)
{
    if (argc > 3) {
        std::cerr << "Usage: color_mask_demo [image_path] [output_dir]\n";
        return 2;
    }

    const fs::path executable_dir = fs::absolute(fs::path(argv[0])).parent_path();
    const fs::path configured_image_path = "D:/Users/yunhai/Desktop/视觉培训/视觉第二节课/demo/示例1.jpg";
    const fs::path bundled_image_path = executable_dir / "keyboard.jpg";
    const fs::path default_image_path = fs::exists(configured_image_path) ? configured_image_path : bundled_image_path;
    const fs::path image_path = argc >= 2 ? fs::path(argv[1]) : default_image_path;
    const fs::path output_dir = argc == 3 ? fs::path(argv[2]) : executable_dir / "output";

    const cv::Mat source = cv::imread(image_path.string(), cv::IMREAD_COLOR);
    if (source.empty()) {
        std::cerr << "Could not read image: " << image_path.string() << '\n';
        return 1;
    }

    std::error_code error;
    fs::create_directories(output_dir, error);
    if (error) {
        std::cerr << "Could not create output directory: " << error.message() << '\n';
        return 1;
    }

    cv::Mat hsv;
    cv::cvtColor(source, hsv, cv::COLOR_BGR2HSV);

    cv::Mat red_low, red_high, red_mask;
    cv::inRange(hsv, detection_config::red_low_min, detection_config::red_low_max, red_low);
    cv::inRange(hsv, detection_config::red_high_min, detection_config::red_high_max, red_high);
    cv::bitwise_or(red_low, red_high, red_mask);

    cv::Mat blue_mask;
    cv::inRange(hsv, detection_config::blue_min, detection_config::blue_max, blue_mask);

    cv::Mat green_mask;
    cv::inRange(hsv, detection_config::green_min, detection_config::green_max, green_mask);

    const bool red_saved = cv::imwrite((output_dir / "red_mask.png").string(), red_mask);
    const bool blue_saved = cv::imwrite((output_dir / "blue_mask.png").string(), blue_mask);
    const bool green_saved = cv::imwrite((output_dir / "green_mask.png").string(), green_mask);

    if (!red_saved || !blue_saved || !green_saved) {
        std::cerr << "Failed to save one or more mask images.\n";
        return 1;
    }

    std::cout << "Image size: " << source.cols << 'x' << source.rows << '\n'
              << "Saved red mask: " << (output_dir / "red_mask.png").string() << '\n'
              << "Saved blue mask: " << (output_dir / "blue_mask.png").string() << '\n'
              << "Saved green mask: " << (output_dir / "green_mask.png").string() << '\n';
    return 0;
}
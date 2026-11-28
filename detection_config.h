#pragma once
#include <opencv2/core.hpp>
#include <string>

namespace detection_config {
    const cv::Scalar red_low_min(0, 100, 100);
    const cv::Scalar red_low_max(5, 255, 255);
    const cv::Scalar red_high_min(170, 100, 100);
    const cv::Scalar red_high_max(180, 255, 255);
    const cv::Scalar blue_min(100, 120, 100);
    const cv::Scalar blue_max(115, 255, 255);
    const cv::Scalar green_min(35, 10, 20);
    const cv::Scalar green_max(85, 255, 255);
}
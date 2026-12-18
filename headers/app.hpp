#pragma once
#include "raylib.h"
#include "IElement.hpp"
#include <vector>
#include <memory>
#include <miniaudio.h>


class App {
private:
    int target_fps;
    std::string title;
    float screen_width;
    float screen_height;
    Color screen_color;

    std::vector<std::unique_ptr<IElement>> _elements;
    ma_device_info _input_devices;
    ma_device_info _output_devices;
    

public:
    App(int target_fps = 30, std::string title = "", float screen_width = 500.0, float screen_height = 1500.0, Color screen_color = BLACK);

    void run();
};
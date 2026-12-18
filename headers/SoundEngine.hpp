#include <miniaudio.h>
#include <filesystem>
#include <vector>



class SoundEngine {
private:
    std::vector<std::filesystem::path> sounds;

public:
    ma_device_info input_devices();
    ma_device_info output_devies();
    void prepare_sounds();
    void initialize_engine();

    void _data_callback();
};
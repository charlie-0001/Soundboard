#define MINIAUDIO_IMPLEMENTATION
#include "headers/miniaudio.h"
#include "headers/app.hpp"
#include <iostream>
#include <string>
#include <filesystem>
#include <vector>


int prepare_sounds();
std::string get_file_name(std::filesystem::path path);
void data_callback(ma_device* p_device, void* p_output, const void* p_input, ma_uint32 frame_count);

std::vector<std::filesystem::path> sounds;


int main() {
    ma_device combined_channels;

    // for current output device
    ma_device_id playback_device_id;
    bool playback_device_id_found = false;

    // for current input device
    ma_device_id capture_device_id;
    bool capture_device_id_found = false;

    // for vbcable
    ma_device_id virtual_cable_id;
    bool vb_cable_id_found = false;

    ma_context context;
    if (ma_context_init(NULL, 0, NULL, &context) != MA_SUCCESS) {
        std::cerr << "Error initializing ma_context!";
        return -1;
    }
    ma_device_info *playback_device_info;
    ma_uint32 playback_count;
    ma_device_info *capture_device_info;
    ma_uint32 capture_count;

    ma_context_get_devices(&context, &playback_device_info, &playback_count, &capture_device_info, &capture_count); // capture = input, playback = output

    for (ma_uint32 i = 0; i < playback_count; i++) {
        std::string name = playback_device_info[i].name;
        if (name.find("CABLE Input") != std::string::npos) {
            virtual_cable_id = playback_device_info[i].id;
            vb_cable_id_found = true;
        }

        if (name.find("Realtek") != std::string::npos) {
            playback_device_id = playback_device_info[i].id;
            playback_device_id_found = true;
        }

        if (vb_cable_id_found && playback_device_id_found) { break; }
    }

    for (ma_uint32 i = 0; i < capture_count; i++) {
        std::string name = capture_device_info[i].name;
        if (name.find("fifine") != std::string::npos) {
            capture_device_id = capture_device_info[i].id;
            capture_device_id_found = true;
        }

        if (capture_device_id_found) { break; }
    }

    if (!vb_cable_id_found || !capture_device_id_found || !playback_device_id_found) {
        std::cerr << "Id of VB-Cable, current input device, or current output device has not been found. Make sure VB-Cable is installed and try again.";
        ma_context_uninit(&context);
        return -1;
    }

    // device to combine mic and soundboard
    ma_engine_config engine_config = ma_engine_config_init();
    engine_config.pContext = &context;
    engine_config.noDevice = MA_TRUE;
    engine_config.channels = 2;
    engine_config.sampleRate = 48000;

    ma_engine engine;
    if (ma_engine_init(&engine_config, &engine) != MA_SUCCESS) {
        std::cerr << "Error initializing ma_engine!";

        ma_context_uninit(&context);
        return -1;
    }

    // device to hear soundboard sounds through your own speakers
    ma_engine_config local_engine_config = ma_engine_config_init();
    local_engine_config.pContext = &context;
    local_engine_config.noDevice = MA_FALSE;
    local_engine_config.pPlaybackDeviceID = &playback_device_id;

    ma_engine local_engine;
    if (ma_engine_init(&local_engine_config, &local_engine) != MA_SUCCESS) {
        std::cerr << "Error initializing ma_engine!";

        ma_engine_uninit(&engine);
        ma_context_uninit(&context);
        return -1;
    }

    ma_device_config device_config = ma_device_config_init(ma_device_type_duplex);
    // current mic
    device_config.capture.pDeviceID = &capture_device_id;
    device_config.capture.format = ma_format_f32;
    device_config.capture.channels = 1;

    // vb-cable
    device_config.playback.pDeviceID = &virtual_cable_id;
    device_config.playback.format = ma_format_f32;
    device_config.playback.channels = 2;

    // general
    device_config.sampleRate = 48000;
    device_config.dataCallback = data_callback;
    device_config.pUserData = &engine;

    if (ma_device_init(&context, &device_config, &combined_channels) != MA_SUCCESS) {
        std::cerr << "Error initializing duplex device!";

        ma_engine_uninit(&local_engine);
        ma_engine_uninit(&engine);
        ma_context_uninit(&context);
        return -1;
    }
    
    if (ma_device_start(&combined_channels) != MA_SUCCESS) {
        std::cerr << "Error starting duplex device!";

        ma_device_uninit(&combined_channels);
        ma_engine_uninit(&local_engine);
        ma_engine_uninit(&engine);
        ma_context_uninit(&context);
        return -1;
    }

    // prepare sounds
    if (prepare_sounds() != 0) {
        std::cerr << "Error when preparing sounds!";

        ma_device_uninit(&combined_channels);
        ma_engine_uninit(&local_engine);
        ma_engine_uninit(&engine);
        ma_context_uninit(&context);
        return -1;
    }


    /*
    for (int i = 0; i < sounds.size(); i++) {
        ma_engine_play_sound(&engine, sounds[i].string().c_str(), NULL);
        ma_engine_play_sound(&local_engine, sounds[i].string().c_str(), NULL);

        Sleep(1000);
    }
    */

    App app(30, "Bee's Soundboard", 500.0, 1500.0, Color(255, 190, 200, 0));
    app.run();

    std::cout << "Program done running!";

    ma_device_uninit(&combined_channels);
    ma_engine_uninit(&local_engine);
    ma_engine_uninit(&engine);
    ma_context_uninit(&context);
    return 0;
}


/**
  * @brief Stores all mp3 file paths into global sounds vector.
  * @throws -1 if theres an error, 0 on success.
  */
int prepare_sounds() {
    std::filesystem::path folder = "sounds";
    if (!std::filesystem::exists(folder)) {
        std::cerr << "Couldn't find sounds folder!";
        return -1;
    }

    for (const auto &entry : std::filesystem::directory_iterator(folder)) {
        if (!entry.is_regular_file()) { continue; }

        std::string extension = entry.path().extension().string();
        if (extension != ".mp3") {
            std::cerr << "All sound files must be .mp3! Could this be a capitalization error?";
            return -1;
        }

        sounds.push_back(entry.path());
    }

    return 0;
}

/*
 * @brief Returns the name of a file as a string.
 */
std::string get_file_name(std::filesystem::path path) {
    return path.stem().string().c_str();
}

void data_callback(ma_device* p_device, void* p_output, const void* p_input, ma_uint32 frame_count) {
    ma_engine *p_engine = (ma_engine*)p_device -> pUserData;
    float *p_out = (float*)p_output;
    const float *p_in = (const float*)p_input;

    ma_engine_read_pcm_frames(p_engine, p_out, frame_count, NULL);

    if (p_in != NULL) {
        for (ma_uint32 i = 0; i < frame_count; i++) {
            p_out[i * 2] += p_in[i];
            p_out[i * 2 + 1] += p_in[i];
        }
    }
}
#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <chrono>
#include <atomic>
#include <mutex>
#include <sstream>
#include <map>
#include <fstream>
#include <filesystem>

// --- Windows Compatibility Layer ---
#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <windows.h>
#define ssize_t int
#define POLLIN 1
struct pollfd { int fd; short events; short revents; };
inline int poll(struct pollfd* fds, int nfds, int timeout) {
    std::this_thread::sleep_for(std::chrono::milliseconds(timeout));
    return 1;
}
#else
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>
#include <string.h>
#include <poll.h>
#endif
// ----------------------------------

#include "json.hpp"
#include "Logger.h"
#include "../include.h"

using json = nlohmann::json;

inline std::atomic<float> aim_target_x{ 0.0f };
inline std::atomic<float> aim_target_y{ 0.0f };
inline std::atomic<bool> aim_target_valid{ false };
inline std::atomic<bool> aim_target_visible{ false };

static inline ImVec2 ToImVec2(const std::vector<float>& arr) {
    if (arr.size() >= 2) return ImVec2(arr[0], arr[1]);
    return ImVec2(0, 0);
}

inline const char* ENTITY_FIFO_PATH = "C:/" PACKAGE_NAME "/imgui/esync";
inline const char* AIM_PATH = "C:/" PACKAGE_NAME "/imgui/aim_target";

struct Entity {
    std::map<std::string, std::vector<float>> bones;
    std::string entity_name;
    bool is_bot;
    bool is_knocked;
    bool is_visible;
    bool is_on_screen;
    int team_id;
    bool is_alive;
    bool is_snap;
    int id;
    float is_health = 0.0f;
    float max_health = 125.0f;
    float is_armor = 0.0f;
    float max_armor = 100.0f;

};

inline std::vector<Entity> entities;
inline std::mutex entities_mutex;
inline std::atomic<bool> entity_thread_running{ false };

static void update_aim_target_internal() {
    std::ifstream file(AIM_PATH);
    if (!file.is_open()) return;

    std::string line;
    if (std::getline(file, line) && !line.empty() && line[0] == '{') {
        try {
            json j = json::parse(line);
            aim_target_x = j.value("x", 0.0f);
            aim_target_y = j.value("y", 0.0f);
            aim_target_valid = j.value("valid", false);
            aim_target_visible = j.value("visible", false);
        }
        catch (...) {}
    }
    file.close();
}

static void entity_reader_thread_func() {
    while (entity_thread_running) {
#ifdef _WIN32
        // Update aim target in background thread
        update_aim_target_internal();

        std::ifstream file(ENTITY_FIFO_PATH);
        if (file.is_open()) {
            std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
            file.close();

            if (!content.empty() && (content[0] == '[' || content[0] == '{')) {
                try {
                    json j = json::parse(content);
                    if (j.is_array()) {
                        std::vector<Entity> new_entities;
                        for (const auto& item : j) {
                            try {
                                Entity e;
                                e.bones = item["bones"].get<std::map<std::string, std::vector<float>>>();
                                e.is_bot = item.value("is_bot", false);
                                e.is_knocked = item.value("is_knocked", false);
                                e.is_visible = item.value("is_visible", false);
                                e.is_on_screen = item.value("is_on_screen", true);
                                e.is_health = item.value("is_health", 0.0f);
                                e.max_health = item.value("max_health", 100.0f);
                                e.is_armor = item.value("is_armor", 0.0f);
                                e.max_armor = item.value("max_armor", 100.0f);
                                e.team_id = item.value("team_id", 0);
                                e.entity_name = item.value("entity_name", "Player");
                                new_entities.push_back(e);
                            } catch (...) {}
                        }

                        std::lock_guard<std::mutex> lock(entities_mutex);
                        entities = std::move(new_entities);
                    }
                }
                catch (...) {}
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(15));
#else
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
#endif
    }
}

static void start_entity_reader() {
    if (entity_thread_running.exchange(true)) return;
    std::thread(entity_reader_thread_func).detach();
}

static void stop_entity_reader() {
    entity_thread_running = false;
}

static std::vector<Entity> get_entities() {
    std::lock_guard<std::mutex> lock(entities_mutex);
    return entities;
}

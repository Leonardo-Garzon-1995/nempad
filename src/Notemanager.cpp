#include "Notemanager.h"

#include <algorithm>
#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

NoteManager::NoteManager(const std::string& filepath)
    :filepath_(filepath)
{}

// PERSISTANCE
void NoteManager::load() {
    std::ifstream file(filepath_);
    if (!file.is_open()) return;

    std::string line;

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        // Format: id|text|timestamp
        std::istringstream ss(line);
        std::string part;
        Note note;

        std::getline(ss, part, '|'); note.id = std::stoi(part);
        std::getline(ss, part, '|'); note.text = part;
        std::getline(ss, part, '|'); note.timestamp = part;

        notes_.push_back(note);
        if (note.id >= nextId_) nextId_ = note.id + 1;
    }
}

void NoteManager::save() const {
    std::ofstream file(filepath_, std::ios::trunc);

    if (!file.is_open()) {
        std::cerr << "error: could not write to " << filepath_ << '\n';
        return;
    }

    for (const auto& n : notes_) {
        file << n.id << "|" << n.text << "|" << n.timestamp << "\n";
    }
}

// OPERATIONS
void NoteManager::add(const std::string& text) {
    notes_.push_back({ nextId_++, text, currentTimestamp() });
    save();

    std::cout << "added note #" << nextId_ - 1 << '\n';
}

void NoteManager::list() const {
    if (notes_.empty()) {
        std::cout << "no notes yet. use mempad add \"your note\"\n";
        return;
    }

    for (const auto& n : notes_) {
        std::cout << "[" << n.id << "] " << n.text
                  << " (" << n.timestamp << ")\n";
    }
}

bool NoteManager::remove(int id) {
    auto it = std::remove_if(notes_.begin(), notes_.end(),
        [id] (const Note& n) { return n.id == id; });

    if (it == notes_.end()) return false;

    notes_.erase(it, notes_.end());
    save();
    return true;
}

// HELPERS

std::string NoteManager::currentTimestamp() const {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::ostringstream ss;
    ss << std::put_time(std::localtime(&t), "%Y-%m-%d %H:%M");
    return ss.str();
}
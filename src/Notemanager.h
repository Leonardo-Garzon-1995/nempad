#pragma once
#include <string>
#include <vector>
#include "Note.h"

class NoteManager {
    public:
        explicit NoteManager(const std::string& filepath);

        void load();
        void save() const;

        void add(const std::string& text);
        void list() const;
        bool remove(int id);
    
    private:
        std::string filepath_;
        std::vector<Note> notes_;
        int nextId_ {1};
        std::string currentTimestamp() const;

};
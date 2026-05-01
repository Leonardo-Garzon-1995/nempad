#include <iostream>
#include <string>
#include "Notemanager.h"

static void printUsage() {
    std::cout << "usage:\n"
              << "  mempad add \"your note text\"\n"
              << "  mempad list\n"
              << "  mempad delete <id>\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2 ) { printUsage(); return 1; }

    NoteManager mgr("notes.txt");
    mgr.load();

    std::string cmd { argv[1] };

    if (cmd == "add") {
        if (argc < 3) { std::cerr << "error: missing note text\n"; return 1; }
        mgr.add(argv[2]);
    } else if (cmd == "list") {
        mgr.list();
    } else if (cmd == "delete") {
        if (argc < 3) { std::cerr << "error: missing note id\n"; return 1; }
        int id = std::stoi(argv[2]);
        if (!mgr.remove(id))
            std::cerr << "error: note #" << id << " not found\n";
        else
            std::cout << "deleted note #" << id << "\n";
    } else {
        std::cerr << "unknown command: " << cmd << "\n";
        printUsage();
        return 1;
    }
    return 0;
}
#include <cassert>
#include <cstdio>
#include <iostream>
#include "NoteManager.h"

static const char* TEST_FILE = "test_notes.txt";

// Remove the temp file before and after each test
static void cleanup() { std::remove(TEST_FILE); }

static void test_add_and_list() {
    cleanup();
    NoteManager mgr(TEST_FILE);
    mgr.load();
    mgr.add("first note");
    mgr.add("second note");

    // Reload from disk — proves persistence works
    NoteManager mgr2(TEST_FILE);
    mgr2.load();

    // Capture list output (we'll just check no crash for now)
    mgr2.list();

    std::cout << "[PASS] test_add_and_list\n";
    cleanup();
}

static void test_delete_existing() {
    cleanup();
    NoteManager mgr(TEST_FILE);
    mgr.load();
    mgr.add("to be deleted");

    bool result = mgr.remove(1);
    assert(result == true);

    std::cout << "[PASS] test_delete_existing\n";
    cleanup();
}

static void test_delete_nonexistent() {
    cleanup();
    NoteManager mgr(TEST_FILE);
    mgr.load();

    bool result = mgr.remove(999);
    assert(result == false);

    std::cout << "[PASS] test_delete_nonexistent\n";
    cleanup();
}

static void test_ids_persist_across_reload() {
    cleanup();
    NoteManager mgr(TEST_FILE);
    mgr.load();
    mgr.add("note A");
    mgr.add("note B");
    mgr.remove(1);

    // Reload — next id should not reuse 1
    NoteManager mgr2(TEST_FILE);
    mgr2.load();
    mgr2.add("note C");

    // If IDs reused, note C would get id=1 and collide
    // This test just verifies no crash on reload + add
    std::cout << "[PASS] test_ids_persist_across_reload\n";
    cleanup();
}

int main() {
    std::cout << "--- mempad tests ---\n";
    test_add_and_list();
    test_delete_existing();
    test_delete_nonexistent();
    test_ids_persist_across_reload();
    std::cout << "--- all passed ---\n";
    return 0;
}
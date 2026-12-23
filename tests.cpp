#include <gtest/gtest.h>
#include <sstream>
#include <cstdio>

#define BOARD_TESTS
#include "../main.cpp"

void clearBoard() {
    developers.clear();
    tasks.clear();
}

void run(void action(), string text) {
    istringstream input(text);
    ostringstream output;
    auto oldInput = cin.rdbuf(input.rdbuf());
    auto oldOutput = cout.rdbuf(output.rdbuf());

    action();

    cin.rdbuf(oldInput);
    cout.rdbuf(oldOutput);
}

TEST(Board, EmptyNames) {
    clearBoard();
    run(addDeveloper, "   \n");
    run(addTask, "\n");
    EXPECT_TRUE(developers.empty());
    EXPECT_TRUE(tasks.empty());
}

TEST(Board, NewTask) {
    clearBoard();
    run(addTask, "My task\n");
    ASSERT_EQ(tasks.size(), 1);
    EXPECT_EQ(tasks[0].name, "My task");
    EXPECT_EQ(tasks[0].status, Backlog);
    EXPECT_EQ(tasks[0].developerId, -1);
}

TEST(Board, InvalidId) {
    clearBoard();
    developers.push_back({1, "Ivan"});
    tasks.push_back({1, "Test"});

    run(assignTask, "1abc\n1\n");
    EXPECT_EQ(tasks[0].developerId, -1);

    run(assignTask, "1\n1\n");
    EXPECT_EQ(tasks[0].developerId, 1);
    EXPECT_EQ(tasks[0].status, Assigned);
}

TEST(Board, NoDeveloper) {
    clearBoard();
    tasks.push_back({1, "Test"});
    run(changeStatus, "1\n3\n");
    EXPECT_EQ(tasks[0].status, Backlog);
}

TEST(Board, ChangeStatus) {
    clearBoard();
    developers.push_back({1, "Ivan"});
    tasks.push_back({1, "Test", Assigned, 1});

    run(changeStatus, "1\n1\n");
    EXPECT_EQ(tasks[0].status, InProgress);

    run(changeStatus, "1\n2\n");
    EXPECT_EQ(tasks[0].status, Blocked);
}

TEST(Board, ReassignDone) {
    clearBoard();
    developers.push_back({1, "Ivan"});
    developers.push_back({2, "Oleg"});
    tasks.push_back({1, "Test", Assigned, 1});

    run(changeStatus, "1\n3\n");
    EXPECT_EQ(tasks[0].status, Done);

    run(assignTask, "1\n2\n");
    EXPECT_EQ(tasks[0].developerId, 2);
    EXPECT_EQ(tasks[0].status, Done);
}

void loadTestFile(string data) {
    string path = testing::TempDir() + "scrum_board_test.txt";
    ASSERT_FALSE(ifstream(path).good());
    ofstream file(path);
    file << data;
    file.close();
    ASSERT_TRUE(file.good());

    run(loadFile, path + "\n");
    std::remove(path.c_str());
}

TEST(Board, BadFile) {
    clearBoard();
    tasks.push_back({1, "Old"});
    loadTestFile("0\n1\n1 99 -1 Test\n");
    ASSERT_EQ(tasks.size(), 1);
    EXPECT_EQ(tasks[0].name, "Old");
}

TEST(Board, LoadBoard) {
    clearBoard();
    loadTestFile("1\n1 Ivan\n1\n1 2 1 My task\n");
    ASSERT_EQ(developers.size(), 1);
    ASSERT_EQ(tasks.size(), 1);
    EXPECT_EQ(developers[0].name, "Ivan");
    EXPECT_EQ(tasks[0].name, "My task");
    EXPECT_EQ(tasks[0].status, InProgress);
}

#include <gtest/gtest.h>
#include "Collection.h"
#include "FileManager.h"
#include "UI.h"

// // Test fixture class for common setup
// class UITest : public ::testing::Test {
//     protected:
//         Collection collection;
//         FileManager file_manager;
//         std::istringstream iss;
//         std::ostringstream oss;
//         UI ui{iss, oss};
// };

// // Test fixture subclasses to give more expressive test failures
// class List : public UITest {};

// TEST_F(List, ValidListCommand)
// {
//     iss.str("list");
//     ui.run();
//     ASSERT_EQ(oss.str(), "World of Warcraft\nSubnautica\nRunescape\nsdf asdf asga\nLeague of Legends\n");
// }
// SPDX-License-Identifier: MIT
// Copyright (c) 2026 ITC Club Hub contributors
#include <gtest/gtest.h>
#include <rapidcsv.h>
#include <fstream>
#include <string>
#include <vector>

TEST(CsvSmokeTest, ReadsEventTitlesAndCapacities) {
    // Load test CSV relative to the project source directory
    std::ifstream stream("tests/data/events.csv");
    ASSERT_TRUE(stream.is_open());
    rapidcsv::Document doc(stream);
    
    const std::vector<std::string> titles = doc.GetColumn<std::string>("title");
    const std::vector<int> capacities = doc.GetColumn<int>("capacity");
    
    // Verify file contents
    ASSERT_EQ(titles.size(), 2U);
    EXPECT_EQ(titles.at(0), "Introduction to Robotics");
    EXPECT_EQ(titles.at(1), "Hackathon Kickoff");
    EXPECT_EQ(capacities.at(0), 25);
    EXPECT_EQ(capacities.at(1), 30);
}
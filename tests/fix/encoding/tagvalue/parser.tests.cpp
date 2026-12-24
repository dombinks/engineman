//
// Created by dom  on 23/12/2026.
//

#include <memory>
#include <sstream>
#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/ostream_sink.h>
#include "parser.h"

TEST_CASE("parser can parse valid fields", "[generators]")
{
  std::string input;
  std::vector<tagvalue::field> expected;
  std::tie(input, expected) =
    GENERATE(table<std::string, std::vector<tagvalue::field>>({
      std::make_tuple("1=A" SOH_STR, std::vector<tagvalue::field>{{1,  "A"}}),
      std::make_tuple("123=ABC" SOH_STR, std::vector<tagvalue::field>{{123,  "ABC"}}),
      std::make_tuple(
        "1=A" SOH_STR "2=B" SOH_STR "3=C" SOH_STR "123=ABC" SOH_STR,
        std::vector<tagvalue::field>{
          {1, "A"},
          {2, "B"},
          {3, "C"},
          {123,  "ABC"}
        }
      ),
      std::make_tuple(
        "8=FIX.4.2" SOH_STR "9=251" SOH_STR "35=D" SOH_STR "49=AFUNDMGR" SOH_STR "56=ABROKER" SOH_STR "34=2" SOH_STR
        "52=2003061501:14:49" SOH_STR "11=12345" SOH_STR "1=111111" SOH_STR "63=0" SOH_STR "64=20030621" SOH_STR
        "21=3" SOH_STR "110=1000" SOH_STR "111=50000" SOH_STR "55=IBM" SOH_STR "48=459200101" SOH_STR "22=1" SOH_STR
        "54=1" SOH_STR "60=2003061501:14:49" SOH_STR "38=5000" SOH_STR "40=1" SOH_STR "44=15.75" SOH_STR "15=USD" SOH_STR
        "59=0" SOH_STR "10=127" SOH_STR,
        std::vector<tagvalue::field>{
          {8, "FIX.4.2"},
          {9, "251"},
          {35, "D"},
          {49, "AFUNDMGR"},
          {56, "ABROKER"},
          {34, "2"},
          {52, "2003061501:14:49"},
          {11, "12345"},
          {1, "111111"},
          {63, "0"},
          {64, "20030621"},
          {21, "3"},
          {110, "1000"},
          {111, "50000"},
          {55, "IBM"},
          {48, "459200101"},
          {22, "1"},
          {54, "1"},
          {60, "2003061501:14:49"},
          {38, "5000"},
          {40, "1"},
          {44, "15.75"},
          {15, "USD"},
          {59, "0"},
          {10,  "127"}
        }
      )
    }));

  std::vector<tagvalue::field> field_list = tagvalue::parse(input);

  CAPTURE(input);
  REQUIRE(field_list == expected);
}

TEST_CASE("parser raises an error when parsing invalid tags", "[generators]") {
  auto oss = std::make_shared<std::ostringstream>();
  auto sink = std::make_shared<spdlog::sinks::ostream_sink_mt>(*oss);
  auto test_logger = std::make_shared<spdlog::logger>("test", sink);

  auto default_logger = spdlog::default_logger();
  spdlog::set_default_logger(test_logger);

  std::string input = GENERATE(values({
      "1.0=A" SOH_STR,
      "0.2=B" SOH_STR,
      "03=C" SOH_STR,
      "=D" SOH_STR,
      "5=" SOH_STR,
      "=" SOH_STR,
      "7" SOH_STR,
      SOH_STR,
      SOH_STR SOH_STR,
    }));

  std::vector<tagvalue::field> field_list = tagvalue::parse(input);

  CAPTURE(input);
  REQUIRE_FALSE(oss->str().empty());

  spdlog::set_default_logger(default_logger);
}
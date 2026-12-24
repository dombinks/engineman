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
      std::make_tuple("2=B" SOH_STR, std::vector<tagvalue::field>{{2,  "B"}}),
      std::make_tuple("3=C" SOH_STR, std::vector<tagvalue::field>{{3,  "C"}}),
      std::make_tuple("123=ABC" SOH_STR, std::vector<tagvalue::field>{{123,  "ABC"}}),
      std::make_tuple("1=A" SOH_STR "2=B" SOH_STR "3=C" SOH_STR "123=ABC" SOH_STR, std::vector<tagvalue::field>{
        {1, "A"},
        {2, "B"},
        {3, "C"},
        {123,  "ABC"}
      })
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
      SOH_STR,
      SOH_STR SOH_STR,
    }));

  std::vector<tagvalue::field> field_list = tagvalue::parse(input);

  CAPTURE(input);
  REQUIRE_FALSE(oss->str().empty());

  spdlog::set_default_logger(default_logger);
}
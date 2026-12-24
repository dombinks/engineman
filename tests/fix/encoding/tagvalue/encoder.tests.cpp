//
// Created by dom  on 23/12/2026.
//

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include "encoder.h"

TEST_CASE("encoder can encode valid fields", "[generators]")
{
  std::vector<tagvalue::field> input;
  std::string expected;
  std::tie(input, expected) =
    GENERATE(table<std::vector<tagvalue::field>, std::string>({
      std::make_tuple(std::vector<tagvalue::field>{{1,  "A"}}, "1=A" SOH_STR),
      std::make_tuple(std::vector<tagvalue::field>{{2,  "B"}}, "2=B" SOH_STR),
      std::make_tuple(std::vector<tagvalue::field>{{3,  "C"}}, "3=C" SOH_STR),
      std::make_tuple(std::vector<tagvalue::field>{{123,  "ABC"}}, "123=ABC" SOH_STR),
      std::make_tuple(std::vector<tagvalue::field>{
        {1, "A"},
        {2, "B"},
        {3, "C"},
        {123,  "ABC"}
      },
      "1=A" SOH_STR "2=B" SOH_STR "3=C" SOH_STR "123=ABC" SOH_STR)
    }));

  std::string encoded = tagvalue::encode(input);

  CAPTURE(input);
  REQUIRE(encoded == expected);
}
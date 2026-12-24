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
      std::make_tuple(std::vector<tagvalue::field>{{1,  "A"}}, "1=A" SOH_STR), std::make_tuple(std::vector<tagvalue::field>{{123,  "ABC"}}, "123=ABC" SOH_STR),
      std::make_tuple(
        std::vector<tagvalue::field>{
          {1, "A"},
          {2, "B"},
          {3, "C"},
          {123,  "ABC"}
        },
        "1=A" SOH_STR "2=B" SOH_STR "3=C" SOH_STR "123=ABC" SOH_STR
      ),
      std::make_tuple(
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
        },
        "8=FIX.4.2" SOH_STR "9=251" SOH_STR "35=D" SOH_STR "49=AFUNDMGR" SOH_STR "56=ABROKER" SOH_STR "34=2" SOH_STR
        "52=2003061501:14:49" SOH_STR "11=12345" SOH_STR "1=111111" SOH_STR "63=0" SOH_STR "64=20030621" SOH_STR
        "21=3" SOH_STR "110=1000" SOH_STR "111=50000" SOH_STR "55=IBM" SOH_STR "48=459200101" SOH_STR "22=1" SOH_STR
        "54=1" SOH_STR "60=2003061501:14:49" SOH_STR "38=5000" SOH_STR "40=1" SOH_STR "44=15.75" SOH_STR "15=USD" SOH_STR
        "59=0" SOH_STR "10=127" SOH_STR
      )
    }));

  std::string encoded = tagvalue::encode(input);

  CAPTURE(input);
  REQUIRE(encoded == expected);
}
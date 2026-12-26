//
// Created by dom on 24/12/2026.
//

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>
#include "validate.h"

TEST_CASE("validate can validate valid fields", "[generators]")
{
  std::vector<tagvalue::field> input =
    GENERATE(values({
      std::vector<tagvalue::field>{
        {BEGIN_STRING, "FIX.4.2"},
        {BODY_LENGTH, "251"},
        {MSG_TYPE, "D"},
        {CHECKSUM,  "127"}
      },
      std::vector<tagvalue::field>{
        {BEGIN_STRING, "FIX.4.2"},
        {BODY_LENGTH, "251"},
        {MSG_TYPE, "D"},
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
        {CHECKSUM,  "127"}
      }
    }));

  bool valid = tagvalue::validate(input);

  CAPTURE(input);
  REQUIRE(valid);
}

TEST_CASE("validate can invalidate invalid fields", "[generators]")
{
  std::vector<tagvalue::field> input =
    GENERATE(values({
      std::vector<tagvalue::field>{
        {BODY_LENGTH, "251"},
        {MSG_TYPE, "D"},
        {CHECKSUM,  "127"}
      },
      std::vector<tagvalue::field>{
        {BEGIN_STRING, "FIX.4.2"},
        {MSG_TYPE, "D"},
        {CHECKSUM,  "127"}
      },
      std::vector<tagvalue::field>{
        {BEGIN_STRING, "FIX.4.2"},
        {BODY_LENGTH, "251"},
        {CHECKSUM,  "127"}
      },
      std::vector<tagvalue::field>{
        {BEGIN_STRING, "FIX.4.2"},
        {BODY_LENGTH, "251"},
        {MSG_TYPE, "D"}
      },
      std::vector<tagvalue::field>{
        {BODY_LENGTH, "251"},
        {MSG_TYPE, "D"},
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
        {CHECKSUM,  "127"}
      },
      std::vector<tagvalue::field>{
        {BEGIN_STRING, "FIX.4.2"},
        {BODY_LENGTH, "251"},
        {MSG_TYPE, "D"},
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
        {59, "0"}
      }
    }));

  bool valid = tagvalue::validate(input);

  CAPTURE(input);
  REQUIRE_FALSE(valid);
}

//
// Created by dom on 22/09/2026.
//

#ifndef ENGINEMAN_CONSTANTS_H
#define ENGINEMAN_CONSTANTS_H

#include <string>

#define SOH '\x01'
#define SOH_STR "\x01"

#define BEGIN_STRING 8
#define BODY_LENGTH 9
#define CHECKSUM 10
#define MSG_TYPE 35

namespace tagvalue
{
  typedef struct field
  {
    int tag;
    std::string value;
    auto operator==(const field& x) const
    {
      return tag == x.tag && value == x.value;
    }
  } field;
}

#endif //ENGINEMAN_CONSTANTS_H
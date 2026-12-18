//
// Created by dom on 22/09/2026.
//

#ifndef ENGINEMAN_CONSTANTS_H
#define ENGINEMAN_CONSTANTS_H

#include <string>

#define SOH '\x01'

namespace tagvalue
{
  typedef struct field
  {
    int tag;
    std::string value;
  } field;
}

#endif //ENGINEMAN_CONSTANTS_H
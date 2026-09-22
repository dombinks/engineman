//
// Created by dom on 22/09/2026.
//

#include "encoder.h"

std::string tagvalue::encode(const std::vector<field>& fields)
{
  std::string out;

  for (const field& field : fields)
  {
    out.push_back('0' + field.tag);
    out.push_back('=');
    out += field.value;
    out.push_back('\x01');;
  }

  return out;
}

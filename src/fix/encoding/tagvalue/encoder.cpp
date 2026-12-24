//
// Created by dom on 22/09/2026.
//

#include "encoder.h"

// Parse a vector of tagvalue fields into a string of raw data
std::string tagvalue::encode(const std::vector<field>& fields)
{
  std::string out;

  for (const field& field : fields)
  {
    out.append(std::to_string(field.tag));
    out.push_back('=');
    out += field.value;
    out.push_back(SOH);;
  }

  return out;
}
//
// Created by dom on 15/09/2026.
//

#include "spdlog/spdlog.h"

#include "parser.h"

int parse_tag(std::string::iterator& it, const std::string::iterator& end)
{
  int tag_num = 0;

  if (*it >= '1' && *it <= '9')
  {
    std::string tag;

    while (it != end && *it >= '0' && *it <= '9')
    {
      tag.push_back(*it++);
    }

    for (char c : tag)
    {
      (tag_num *= 10) += (c - '0');
    }
  }
  else if (*it != '0' || ++it != end)
  {
    tag_num = -1;
  }

  return tag_num;
}

void next_field(std::string::iterator& it, const std::string::iterator& end)
{
  while (it != end && *it != SOH)
    ++it;

  if (it != end)
    ++it;
}

// Parse a string of raw data into a vector of tagvalue fields
// Any malformed field is ignored
std::vector<tagvalue::field> tagvalue::parse(std::string data)
{
  std::vector<field> fields;

  for (std::string::iterator it = data.begin(); it != data.end();)
  {
    int tag = parse_tag(it, data.end());
    if (tag == -1 || (it != data.end() && (*it++ != '=' || *it == SOH)))
    {
      spdlog::error("Unable to parse tag-value field");
      next_field(it, data.end());
      continue;
    }

    std::string value;

    while (it != data.end() && *it != SOH)
    {
      value.push_back(*it++);
    }

    if (it == data.end())
      break;
    ++it;

    fields.push_back({tag, value});
  }

  return fields;
}

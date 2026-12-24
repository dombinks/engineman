//
// Created by dom on 24/12/2026.
//

#include "validate.h"

bool tagvalue::validate(const std::vector<field>& fields)
{
  const bool first_tag_is_begin_string = fields[0].tag == BEGIN_STRING;
  const bool second_tag_is_body_length = fields[1].tag == BODY_LENGTH;
  const bool third_tag_is_msg_type = fields[2].tag == MSG_TYPE;
  const bool last_tag_is_checksum = fields[fields.size() - 1].tag == CHECKSUM;

  return first_tag_is_begin_string && second_tag_is_body_length && third_tag_is_msg_type && last_tag_is_checksum;
}
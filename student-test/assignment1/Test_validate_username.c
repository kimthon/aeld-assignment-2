#include "../../assignment-autotest/test/assignment1/username-from-conf-file.h"
#include "../../examples/autotest-validate/autotest-validate.h"
#include "unity.h"
#include <stdbool.h>
#include <stdlib.h>

void test_validate_my_username() {
  char *username_from_conf = malloc_username_from_conf_file();
  const char *username_from_code = my_username();

  TEST_ASSERT_EQUAL_STRING_MESSAGE(username_from_code, username_from_conf,
                                   "ERROR");

  free(username_from_conf);
}

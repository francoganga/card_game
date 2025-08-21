#include "../src/common.h"
#include "../src/game.h"
#include "../src/ui.h"
#include "raylib.h"
#include "unity.h"




void setUp(void)
{
}

void tearDown(void)
{
}

void test_add(void) {
    TEST_ASSERT_EQUAL_INT(5, 6);
}

int main() {


    UNITY_BEGIN();
    RUN_TEST(test_add);


    return UNITY_END();
}

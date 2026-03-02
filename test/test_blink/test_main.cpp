#include <unity.h>
#include "blink_logic.h"

void test_fast_delay(){
    TEST_ASSERT_EQUAL(200, getFastDelay());
}

void test_slow_delay(){
    TEST_ASSERT_EQUAL(800, getSlowDelay());
}

void setup(){
    UNITY_BEGIN();
    RUN_TEST(test_fast_delay);
    RUN_TEST(test_slow_delay);
    UNITY_END();
}

void loop()
{
    
}
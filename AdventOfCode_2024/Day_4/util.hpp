#pragma once
#include "JakeTest.hpp"
#include "day4.hpp"

void TestExpectedLetters()
{
    JWB::TEST test("Test next letter");
    bool status = true;
    size_t count = 0;
    status &= test.assertEquals<char>('M', getExpected('X'), count++);
    status &= test.assertEquals<char>('A', getExpected('M'), count++);
    status &= test.assertEquals<char>('S', getExpected('A'), count++);
    status &= test.assertEquals<char>('!', getExpected('S'), count++);
    status &= test.assertEquals<char>('?', getExpected('Q'), count++);
    status &= test.assertEquals<char>('?', getExpected('e'), count++);
    JWB::RunEndCheck(status);
}


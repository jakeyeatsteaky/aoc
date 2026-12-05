#include "AOC_Utilities.hpp"
#include <cmath>
#include <stdio.h>
#include <vector>
#include <fstream>
#include <sstream>
#include <cstdint>
#include <algorithm>

#if 0

    Determine if  the value can be derived using * or +
    return the sum of test values which can be solveable

    Parse the input into what data structure:
        value : vector
        std::pair<uint64_t, std::vector<int>> -> equation

    How to solve:
        lets say an equation has n numbers in its vector.  
        there are 2^(n-1) possible combinations for the operators:
            i.e. n = 2.  theres 2 possible operator combinations (just + or *)
                 n = 3: theres 4 possible combinations (2^2): ++, +*, *+, **

    Lets roll with this idea.  This is a tree problem

    At any given Value : List pair, there exists 2 subnodes: a + and * node with the value, and the last element in the list
    The base case and or leaf is where list.size() == 2

    e.g.:

    292: 11 6 16 20

             292 : 11 6 16 20
              /\
             /  \
            /    \ 
           /      \
          /        \
    292/20          292-20
14.6: 11 6 16       272: 11 6 16            Base Case:
max(list) = 16      --> 2 nodes             272/16: 11 6        272-16: 11 6
14.6 < max(list)                            17: 11 6            256: 11 6
Therefore                                   11+6 or 11*6        256 != 11+6 or 11*6
return false                                     +               return false 

Psedocode:
    if (!base Case)
        ret = goLeft
        if (!ret)
            return goRight

    THIRD ATTEMPT:  140737488343544 (too high) -->   treats all uint64_t as double
                    2717844238327
    FIRST ATTEMPT:  2660874890737 (too high) -->    only uint64_t
                    1620690235709 (right answer) --> checking first value against MAX(list) should be >=, not just >
    SECOND ATTEMPT: 1261146094482 (too low) -->     does division as a double, if it isnt a clean division, return false

#endif

using Combo = std::vector<std::vector<char>>;
using Node = std::pair<double, std::vector<uint32_t>>;

typedef enum 
{
    Multiplication,
    Addition,
    Concatenation
} ChildType;

static uint32_t maxListItem = 0;
auto parseFile(const std::string& filePath) -> std::vector<Node>
{
    std::vector<Node> ret {};

    std::fstream file(filePath);
    if (!file) {
        printf("Unable to open file at %s\n", filePath.c_str());
        return ret;
    } 

    std::string line;
    while (std::getline(file, line)) {
        Node node;
        size_t pos = line.find(':');
        double total = (double)stoll(line.substr(0, pos));
        node.first = total;
        
        std::stringstream ss(line.substr(pos+2, std::string_view::npos));
        std::string num;
        while (std::getline(ss, num, ' ')) {
            uint32_t uNum = (uint32_t)stoll(num);
            node.second.push_back(uNum);   
            if (uNum > maxListItem)
                maxListItem = uNum;
        }
        
        ret.push_back(node);
    }
    return ret;
}

bool concatMatch(double ans, uint32_t match)
{
    std::string sAns = std::to_string((uint64_t)ans);
    std::string sMatch = std::to_string(match);

    std::string::reverse_iterator rIt = sMatch.rbegin();
    std::string::reverse_iterator rAns = sAns.rbegin();
    for ( ; rIt != sMatch.rend(); ++rIt) {
        if (*rIt != *rAns)
            return false;        
        ++rAns;
    }
    return true;
}

std::vector<std::pair<std::string, std::string>> stringies{};
bool concatMatch(const Node& node)
{
    std::string sAns = std::to_string((uint64_t)node.first);
    std::string sMatch;
    for (const uint32_t num : node.second) {
        std::string sNum  = std::to_string(num);
        sMatch += sNum;
    }

    if (sAns.size() != sMatch.size())
        return false;

    std::string::reverse_iterator rIt = sMatch.rbegin();
    std::string::reverse_iterator rAns = sAns.rbegin();
    for ( ; rIt != sMatch.rend(); ++rIt) {
        if (*rIt != *rAns) {
            std::pair<std::string, std::string> p(sAns, sMatch);
            stringies.push_back(p);
            return false;        
        }
        ++rAns;
    }
    return true;
}

int getOrderMultiplier(uint32_t num)
{
    // ex getOrderMultiplier(452) = 1000
    // returns the order of magnitude = to the number of digits of input

    if (num < 10)
        return 10;
    if (num >= 10 && num < 99)
        return 100;
    if (num >= 100 && num < 999)
        return 1000;
    if (num >= 1000 && num < 9999)
        return 10000;
    if (num >= 10000 && num < 99999)
        return 100000;
    if (num >= 100000 && num < 999999)
        return 1000000;
    if (num >= 1000000 && num < 9999999)
        return 10000000;
    if (num >= 100000000 && num < 99999999)
        return 1000000000;
    return 0;
}

Node deconstructNode(const Node& node)
{
    Node deconstructed;

    size_t listSize = node.second.size();
    uint32_t lastElement = node.second.at(listSize-1);
    int orderOfRemoval = getOrderMultiplier(lastElement);

    uint64_t zAns = node.first/orderOfRemoval;
    deconstructed.first = (double)zAns;
    deconstructed.second = node.second;
    deconstructed.second.pop_back();

    return deconstructed;
}

Node getChildNodes(const Node& node, const ChildType type, bool& valid)
{
    Node newNode;
    if (type == ChildType::Multiplication) {
        size_t listSize = node.second.size();
        uint32_t lastElement = node.second.at(listSize-1);
        double newAns = (lastElement != 0) ? (node.first / lastElement) : node.first;
        uint64_t truncated = static_cast<uint64_t>(newAns);
        valid = (truncated == newAns);
        newNode.first = newAns;
        newNode.second = node.second;
        newNode.second.pop_back();
    }
    if (type == ChildType::Addition) {
        size_t listSize = node.second.size();
        uint32_t lastElement = node.second.at(listSize-1);
        double newAns = node.first - lastElement;
        newNode.first = newAns;
        newNode.second = node.second;
        newNode.second.pop_back();
        valid = true;
    }

    if (type == ChildType::Concatenation) {
        size_t listSize = node.second.size();
        uint32_t lastElement = node.second.at(listSize-1);
        if (concatMatch(node.first, lastElement)) {
            newNode = deconstructNode(node);
        }
        valid = newNode.second.size() > 0;
    }
    
    return newNode;
}

uint32_t getMaxElement(const std::vector<uint32_t>& elements)
{
    uint32_t maxSoFar = 0;
    for (int i = 0; i < elements.size(); i++) {
        if (elements[i] > maxSoFar)
            maxSoFar = elements[i];
    }
    return maxSoFar;
}

bool isValid(const Node& node, std::string& str, bool checkConcat)
{
    if (node.second.size() == 2) {
        bool mult = (node.first == node.second[0] * node.second[1]);
        if (mult) {
            str = "* ";
            return mult;
        }

        bool add = (node.first == node.second[0] + node.second[1]);
        if (add) {
            str = "+ ";
            return add;
        }

        bool concat = (checkConcat) ? concatMatch(node) : false;
        if (concat) {
            str = "|| ";
            return concat;
        }
        return false;
    }

    bool multOk;
    // goLeft -> multiplication
    Node leftChild = getChildNodes(node, ChildType::Multiplication, multOk);
    uint32_t max = getMaxElement(leftChild.second);
    bool leftValid = (leftChild.first >= max && multOk) ? isValid(leftChild, str, checkConcat) : false;
    if (leftValid) {
        str += "* ";    
        return leftValid;
    }

    if (checkConcat) {
        Node catChild = getChildNodes(node, ChildType::Concatenation, multOk);
        uint32_t maxCat = getMaxElement(catChild.second);
        bool catValid = (catChild.first >= maxCat && multOk) ? isValid(catChild, str, checkConcat) : false;
        if (catValid) {
            str += "|| ";
            return catValid;
        }
    }

    // goRight -> addition
    Node rightChild = getChildNodes(node, ChildType::Addition, multOk);
    uint32_t maxR = getMaxElement(rightChild.second);
    bool rightValid = (rightChild.first >= maxR && multOk) ? isValid(rightChild, str, checkConcat) : false;
    if (rightValid) {
        str += "+ ";
        return rightValid;
    }

    return false;
}

void writeNode(Node node, std::fstream& file, const std::string formula = "")
{
    std::string line;
    line.append(std::to_string((uint64_t)node.first));
    line.append(": ");
    for (int i = 0; i < node.second.size(); i++) {
        std::string apnd = std::to_string(node.second[i]);
        if (i < node.second.size()-1)
            apnd += ", ";
        line.append(apnd);    
    }
    if (!formula.empty())  file << line << " --> " << formula << std::endl;
    else file << line << std::endl;
}

#define PART_2 0
#if PART_2
    including the concatenation operator

    [x] store failed nodes in a new list because we only need to check previously failed nodes
    [ ] for each node, try every combination of concatenation:

     x y z a -> N elements, N-1 concats
     xy z a 01 2 3
     x yz a 0 12 3
     x y za 0 1 23
    
    Abovew didnt work_____________________________

    Now how can I add a third child to the node path search
    basically, if I am "unconcatting" it would be removing the 
    last number of the list.

    If this number matches the end of the list, then further exploration  can be done

    Third attempt -> 226363662216746 TOO HIGH -> did not fail if truncated != ans
                     
    First attempt -> 146438502501760 TOO HIGH
    Second attempt -> 145388805682444 TOO LOW

    fourth attemp -> 2046800592634 too low
    

#endif

auto getConcatenatedList(const Node& node) -> std::vector<Node>
{
    std::vector<Node> ret {};
    int numCombinations = node.second.size()-1;
    
    Node nodeToAdd;
    nodeToAdd.first = node.first;
    for (int i = 0; i < numCombinations; i++) {
        std::vector<uint32_t> inner{};
        bool shiftHasOccured = false;
        for(int j = 0; j < numCombinations; j++) {
            if (j == i) {
                shiftHasOccured = true;
                int multiplier = getOrderMultiplier(node.second[i+1]);
                uint32_t concatenated = node.second[i]*multiplier + node.second[i+1];
                inner.push_back(concatenated);
            } else {
                if (shiftHasOccured)
                    inner.push_back(node.second[j+1]);
                else
                    inner.push_back(node.second[j]);
            }
        }
        nodeToAdd.second = inner;
        ret.push_back(nodeToAdd);
        nodeToAdd.second.clear();
    }

    return ret;
}

void sortFile(const std::string& filePath);
void TestOperatorOrder();

// getting all the possible permutations where order matters
// x^y where x is the number of items, and y is the number of slots
// i.e. 3 items in 2 ways = 9 possible permutations
// AA AB AC BA BB BC CA CB CC
std::vector<char> operators = {'*', '+', '|'};
void getOperatorCombinations(Combo& combo, const size_t levels)
{
    if (levels != 1)
        getOperatorCombinations(combo, levels-1);

    if (!combo.size()) {
        for(int i = 0; i < operators.size(); i++) {
            std::vector<char> inner {operators[i]};
            combo.push_back(inner);
        }
    } else {
        // I need to explain to my future self what I actually did here because it took multiple days
        // of trying to figure out how to do this.
        // basically, where I went wrong was not creating a new combo and setting the passed by reference combo 
        // equal to the newly created one
        Combo newCombo {};
        Combo oldCombo = combo;
        for (int i = 0; i < oldCombo.size(); i++) {
            std::vector<char> oldInner = oldCombo[i];
            for(int j = 0; j < operators.size(); j++) {
                std::vector<char> newInner = oldInner;
                newInner.push_back(operators[j]);
                newCombo.push_back(newInner);
            }
        }
        combo = newCombo;
    }

}

uint64_t numConcat(uint32_t left, uint32_t right) 
{
    uint64_t ans = 0;
    std::string sLeft = std::to_string(left);
    std::string sRight = std::to_string(right);

    std::string sAns = sLeft += sRight;

    ans = stoul(sAns);

    return ans;
}

double perform(uint32_t left, uint32_t right, char op)
{
    double ans = 0;
    switch (op)
    {
        case '*':
        {
            ans = (double)left * (double)right;
            break;
        }

        case '+':
        {
            ans = (double)left + (double)right;
            break;
        }

        case '|':
        {
            ans = (double)numConcat(left, right);
            break;
        }

        default:
            break;
    }
    return ans;
}

bool evaluate(const std::vector<char>& operatorList, double total, const std::vector<uint32_t>& elements)
{
    size_t left = 0;
    size_t right = 1;
    double thisTotal = 0;
    double previousVal = elements[left];
    // //the problem is here
    // astart hererererer
    while (right < elements.size()) {
        thisTotal = perform(previousVal, elements[right], operatorList[left]);
        previousVal = thisTotal;
        ++left;
        ++right;
    }

    return thisTotal == total;
}

bool isValidBruteForce(const Node& node)
{
    size_t numOperators = node.second.size() -1;
    Combo possibleCombinations{};
    getOperatorCombinations(possibleCombinations, numOperators);
    bool eval = false;
    for(const auto& combination : possibleCombinations) {
        eval = evaluate(combination, node.first, node.second);
        if (eval)
            break;
    }
    return eval;

}


int main(int argc, char** argv)
{
    TestOperatorOrder();

    Timer::Instance().Start();
    std::fstream fileSuccess("output_success.txt", std::ios::out);
    std::fstream fileFailed("output_failure.txt", std::ios::out);

    if (!fileSuccess.is_open() || !fileFailed.is_open())
        return -1;

    double sum = 0;
    std::vector<Node> nodes = parseFile("input.txt");
    std::vector<Node> failed {};


    bool checkConcat = true;
    for (const auto& node : nodes) {
        std::string str("");
        if (isValid(node, str, checkConcat)) {
            sum += node.first;
            writeNode(node, fileSuccess, str);
        }
        else {
            failed.push_back(node);
            writeNode(node, fileFailed, str);
        }
    }
    Timer::Instance().End();
    printf("Sum: %lf\nMax List Item: %u\n", sum, maxListItem);
    fileSuccess.close();
    fileFailed.close();

    
    for(const auto& vec : failed) {
        if (isValidBruteForce(vec)) {
            sum += vec.first;
        }
    }
    printf("Sum: %lf\nMax List Item: %u\n", sum, maxListItem);
    sortFile("output_failure.txt");
    return 0;
}

void sortFile(const std::string& filePath)
{
    std::vector<Node> nodes = parseFile(filePath);

    struct {
        bool operator()(Node a, Node b) const { return a.second.size() < b.second.size(); }
    } customLess;

    std::sort(nodes.begin(), nodes.end(), customLess);
    
    std::fstream fileFailed("output_failure.txt", std::ios::out);

    for(const auto& node: nodes) {
        writeNode(node, fileFailed);
    }

    fileFailed.close();

}

void TestOperatorOrder()
{
    for (int i = 1; i < 12; i++) {
        Combo combo{};
        getOperatorCombinations(combo, i);
        bool b = (combo.size() == std::pow(3,i));
        if (!b)
            printf("\tTEST FAILED YA FUCK\n");
    }

    printf("\tTEST PASSED\n");
}
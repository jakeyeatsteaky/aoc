#include <stdio.h>
#include <vector>
#include <fstream>
#include <sstream>
#include <cstdint>
#if 0
    X|Y means x must be printed at some point before y

    Page order rules and pages to produce (input)

    Within each update, the order rules that involve pages which are not in the update are ignored

    You need to know:
    1) is an update correctly ordered?
    2) if (correctly Ordered), what is the middle page number?

    return Sum(middlePages of correctlyOrdered);

#endif
using Rules = std::vector<std::pair<int,int>>;
using Updates = std::vector<std::vector<int>>;

Rules getRules(const std::string& path)
{
    Rules rules{};
    std::fstream file(path);
    if (!file) {
        printf("Unable to parse file\n");
        return rules;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::pair<int,int> rule;

        size_t pos_divider = line.find('|');
        if (pos_divider == std::string_view::npos)
            continue;
        int x = stoi(line.substr(0, pos_divider));
        int y = stoi(line.substr(pos_divider+1, pos_divider));

        rule.first = x;
        rule.second = y;

        rules.push_back(rule);
    }

    file.close();
    return rules;
}

void printRule(const Rules& rule, int idx)
{
    if (idx < 0 || idx > rule.size()-1)
        return;
    printf("Rule at idx %d: %d|%d\n", idx, rule.at(idx).first, rule.at(idx).second);
}

Updates getUpdates(const std::string& path)
{
    Updates updates {};
    std::fstream file(path, std::ios::in | std::ios::binary);
    if (!file) {
        printf("Could not get Updates\n" );
        return updates;
    }

    std::string line;
    while (std::getline(file,line)) {
        if (line == "")
            break;
    }

    while (std::getline(file, line)) {
        std::vector<int> inner{};
        int page = 0;

        std::stringstream stream(line);
        std::string str;

        int idx = 0;
        while (std::getline(stream, str, ',')) {
            inner.push_back(stoi(str));
        }
        updates.push_back(inner);
    }

    file.close();
    return updates;
}

Rules getRelevantRules(const Rules& rules, int page)
{
    std::vector<std::pair<int,int>> relevant{};
    for (const auto& rule : rules) {
        if (page == rule.first || page == rule.second)
            relevant.push_back(rule);
    }
    return relevant;
}

int getIdx(const std::vector<int>& update, int page)
{
    for (int i = 0; i < update.size(); i++) {
        if (update[i] == page)
            return i;
    }
    return -1;
}

auto isValid(const std::vector<int>& update, const std::vector<std::pair<int,int>>& rules) -> std::pair<int,int>
{
    std::pair<int,int> ret(-2,-2);
    // return -2,-2 on valid
    for( int i = 0; i < rules.size(); i++) {
        std::pair<int,int> rule = rules[i];
	    int idx_first = getIdx(update, rule.first);
        int idx_second = getIdx(update,rule.second);
        if (idx_first == -1 || idx_second == -1)
            continue;
	    if (idx_first > idx_second) {
            printf("False, idx of %d is greater than idx of %d\n", rule.first, rule.second);   
	        return rule;
        }
    }

    return ret;
}

void shift(std::vector<int>& modifiedList, int pageToMove) 
{
    size_t currentIdx = 0;
    for (int i = 0; i < modifiedList.size(); i++) {
        if (modifiedList[i] == pageToMove) {
            currentIdx = i;
            break;
        }
    }

    if (currentIdx == modifiedList.size() - 1)
        return;

    int temp = modifiedList[currentIdx+1];
    modifiedList[currentIdx+1] = modifiedList[currentIdx];
    modifiedList[currentIdx] = temp;

}

auto fixOrder(const std::vector<int>& incorrect, const Rules& rules) -> std::vector<int>
{
    std::vector<int> correct = incorrect;
    bool keepChecking = true;
    
    while (keepChecking) {
        for (int i = 0; i < correct.size(); i++) {
            Rules relevant = getRelevantRules(rules, correct[i]);
            std::pair<int,int> failedRule = isValid(correct, relevant);
            if ((failedRule.first != -2) || (failedRule.second != -2))
            {
                while (getIdx(correct, failedRule.first) > getIdx(correct, failedRule.second)) {
                    // shift failedRule.first up one in the vector
                    shift(correct, failedRule.second);
                }
                i = -1;
            }
        }
        keepChecking = false;
    }

    return correct;
}

int main(int argc, char** argv)
{
    Rules rules = getRules("input.txt");
    Updates updates = getUpdates("input.txt");

    Rules _rules = getRules("input_test.txt");
    Updates _updates = getUpdates("input_test.txt");

    Updates incorrectly_ordered{};
    long sum = 0;
    for(size_t i = 0; i < updates.size(); i++) {
        std::pair<int,int> valid (-2,-2);
        for (const auto& page : updates[i]) {
            Rules relevant = getRelevantRules(rules, page);
            valid = isValid(updates[i], relevant);
            if ((valid.first != -2) || (valid.second != -2)) {
                incorrectly_ordered.push_back(updates[i]);
                break;   
            }
        }
        if((valid.first != -2) || (valid.second != -2))
            continue;
        size_t mid = updates[i].size()/2;
        sum += updates[i][mid];
    }

    long reordered_sum = 0;
    for (const auto& updated : incorrectly_ordered) {
        std::vector<int> correct = fixOrder(updated, rules);
        
        size_t mid = correct.size()/2;
        reordered_sum += correct[mid];
        
    }

    return 0;
}

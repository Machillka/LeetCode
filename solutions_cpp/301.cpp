#include <cstddef>
#include <queue>
#include <unordered_set>
#include <utility>
#include <vector>
#include <string>

using std::string;
using std::vector;

class Solution
{
  public:
    vector<string> removeInvalidParentheses(string s)
    {
        auto isValid = [](const string& s) -> bool
        {
            int top = 0;
            for (auto c : s)
            {
                if (c == '(')
                    top++;
                else if (c == ')')
                    top--;
                if (top < 0)
                    return false;
            }
            return top == 0;
        };

        vector<string> ans;
        std::queue<string> q;
        std::unordered_set<string> visited;

        q.push(s);
        visited.insert(s);
        bool found = false;

        while (!q.empty())
        {
            size_t levelSize = q.size();

            // foreach current level
            for (size_t k = 0; k < levelSize; k++)
            {
                string cur = q.front();
                q.pop();

                if (isValid(cur))
                {
                    ans.push_back(cur);
                    found = true;
                }

                // 已经找到之后不需要继续从当前节点生成下一层的状态
                if (found)
                    continue;

                for (size_t i = 0; i < cur.size(); i++)
                {
                    if (cur[i] != '(' && cur[i] != ')')
                        continue;
                    // 剪枝，对于相同的括号，删除一个即可
                    if (i > 0 && cur[i] == cur[i - 1])
                        continue;

                    string next = cur.substr(0, i) + cur.substr(i + 1);

                    if (visited.insert(next).second)
                    {
                        q.push(next);
                    }
                }
            }

            if (found)
                break;
        }

        return ans;
    }
};
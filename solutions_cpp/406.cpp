#include <algorithm>
#include <vector>

using std::vector;

class Solution
{
  public:
    vector<vector<int>> reconstructQueue(vector<vector<int>>& people)
    {
        std::sort(people.begin(),
                  people.end(),
                  [](const vector<int>& first, const vector<int>& second) -> bool
                  {
                      if (first[0] == second[0])
                      {
                          return first[1] < second[1]; // 身高相同时，k 小的排前面
                      }
                      return first[0] > second[0]; // 身高不同时，高的排前面
                  });

        vector<vector<int>> res;
        res.reserve(people.size());

        for (const auto& p : people)
        {
            res.insert(res.begin() + p[1], p);
        }

        return res;
    }
};
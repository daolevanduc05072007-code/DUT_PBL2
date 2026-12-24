#pragma once
#include <vector>
#include <string>

using namespace std;

class Level
{
    private:

        vector<vector<string>> AllLevels;

    public:

        Level();
        ~Level() = default;

        int GetSizeLevel() const;
        const vector<string>& GetLevel(int Index) const;

};
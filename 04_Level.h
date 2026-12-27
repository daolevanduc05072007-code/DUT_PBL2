#pragma once
#include <vector>
#include <string>

using namespace std;

// LỚP Level: chứa bản đồ của tất cả các màn.
class Level
{
    private:

        vector<vector<string>> AllLevels;  // danh sách màn; mỗi màn là nhiều dòng chữ

    public:

        Level();  // *** constructor: ghi sẵn bản đồ các màn
        ~Level() = default;  // destructor mặc định, không cần dọn dẹp gì

        int GetSizeLevel() const;  // (riêng lẻ - phục vụ class Game) tổng số màn
        const vector<string>& GetLevel(int Index) const;  // (riêng lẻ - phục vụ class Game) lấy bản đồ màn số Index

};
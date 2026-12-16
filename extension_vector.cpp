#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
using namespace std;
enum class SeatType
{
    Standard,
    Quiet
};
class Time
{
public:
    Time(int h = 0, int m = 0) : hour(h), minute(m)
    {
    }
    int toMinutes() const
    {
        return hour * 60 + minute;
    }
    void show() const
    {
        cout << setfill('0') << setw(2) << hour << ':' << setw(2) << minute << setfill(' ');
    }
private:
    int hour, minute;
};
class StudySession
{
public:
    StudySession(int id, const string& name, SeatType type, const Time& start)
        : id(id), name(name), type(type), startTime(start), endTime(), finished(false)
    {
    }
    StudySession(const StudySession& other) = default;
    int getId() const
    {
        return id;
    }
    const string& getName() const
    {
        return name;
    }
    void setName(const string& newName)
    {
        name = newName;
    }
    bool finish(const Time& end)
    {
        if (finished)
        {
            return false;
        }
        if (end.toMinutes() <= startTime.toMinutes())
        {
            return false;
        }
        endTime = end;
        finished = true;
        return true;
    }
    bool isFinished() const
    {
        return finished;
    }
    int durationMinutes() const
    {
        return finished ? (endTime.toMinutes() - startTime.toMinutes()) : 0;
    }
    int feeYuan() const
    {
        if (!finished)
        {
            return 0;
        }
        const int unitPrice = (type == SeatType::Standard) ? 2 : 3;
        const int units = (durationMinutes() + 29) / 30;
        return units * unitPrice;
    }
    void show() const
    {
        cout << "编号" << id << "  姓名" << name << "  " << (type == SeatType::Standard ? "标准座" : "安静座") << "  ";
        startTime.show();
        if (!finished)
        {
            cout << " - --:--   使用中/待结算" << endl;
        }
        else
        {
            cout << " - ";
            endTime.show();
            cout << "   " << durationMinutes() << "分钟   " << feeYuan() << "元" << endl;
        }
    }
private:
    int id;
    string name;
    SeatType type;
    Time startTime, endTime;
    bool finished;
};
static StudySession* findByIdVector(vector<StudySession>& v, int id)
{
    for (auto& item : v)
    {
        if (item.getId() == id)
        {
            return &item;
        }
    }
    return nullptr;
}
static int countFinishedVector(const vector<StudySession>& v)
{
    int count = 0;
    for (const auto& item : v)
    {
        if (item.isFinished())
        {
            ++count;
        }
    }
    return count;
}
static int totalFeeVector(const vector<StudySession>& v)
{
    int sum = 0;
    for (const auto& item : v)
    {
        sum += item.feeYuan();
    }
    return sum;
}
int main()
{
    cout << boolalpha;
    cout << "===== 拓展A：vector<StudySession> =====" << endl;
    vector<StudySession> records;
    records.push_back(StudySession(101, "张同学", SeatType::Standard, Time(8, 10)));
    records.push_back(StudySession(202, "李同学", SeatType::Quiet, Time(9, 0)));
    records.push_back(StudySession(303, "Chen Ming", SeatType::Standard, Time(10, 0)));
    records.push_back(StudySession(404, "Wang Fang", SeatType::Quiet, Time(11, 0)));
    StudySession* p404 = findByIdVector(records, 404);
    if (p404 != nullptr)
    {
        bool ok = p404->finish(Time(11, 30));
        cout << "查找404并结算：" << (ok ? "成功" : "失败") << "，是否等于&records[3]：" << (p404 == &records[3] ? "是" : "否") << endl;
    }
    records[0].finish(Time(9, 5));
    records[1].finish(Time(10, 31));
    cout << "vector全部记录：" << endl;
    for (const auto& item : records)
    {
        item.show();
    }
    int finished = countFinishedVector(records);
    int fee = totalFeeVector(records);
    cout << "vector汇总：已结束" << finished << "条，使用中" << (static_cast<int>(records.size()) - finished) << "条，总费用" << fee << "元" << endl;
    return 0;
}
#include <iostream>
#include <iomanip>
#include <string>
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
StudySession* findById(StudySession* a, int n, int id)
{
    if (a == nullptr || n <= 0)
    {
        return nullptr;
    }
    for (int i = 0; i < n; ++i)
    {
        if (a[i].getId() == id)
        {
            return &a[i];
        }
    }
    return nullptr;
}
int countFinished(const StudySession* a, int n)
{
    if (a == nullptr || n <= 0)
    {
        return 0;
    }
    int count = 0;
    for (int i = 0; i < n; ++i)
    {
        if (a[i].isFinished())
        {
            ++count;
        }
    }
    return count;
}
int totalFee(const StudySession* a, int n)
{
    if (a == nullptr || n <= 0)
    {
        return 0;
    }
    int sum = 0;
    for (int i = 0; i < n; ++i)
    {
        sum += a[i].feeYuan();
    }
    return sum;
}
int totalTests = 0;
int passedTests = 0;
void check(bool condition, const string& message)
{
    ++totalTests;
    if (condition)
    {
        ++passedTests;
        cout << "[通过] " << message << endl;
    }
    else
    {
        cout << "[失败] " << message << endl;
    }
}
void runRequiredTests()
{
    cout << "===== 必做测试 =====" << endl;
    Time dft;
    Time t810(8, 10);
    cout << "测试1: ";
    dft.show();
    cout << " / " << dft.toMinutes() << " 分钟; ";
    t810.show();
    cout << " / " << t810.toMinutes() << " 分钟" << endl;
    check(dft.toMinutes() == 0, "测试1a 默认Time为00:00 / 0分钟");
    check(t810.toMinutes() == 490, "测试1b Time(8,10)为08:10 / 490分钟");
    StudySession s2(202, "李同学", SeatType::Quiet, Time(9, 0));
    check(!s2.isFinished() && s2.durationMinutes() == 0 && s2.feeYuan() == 0, "测试2 新记录未结束，isFinished=false，时长和费用为0");
    s2.show();
    StudySession s3a(101, "张同学", SeatType::Standard, Time(8, 10));
    bool ok3a = s3a.finish(Time(9, 5));
    check(ok3a && s3a.durationMinutes() == 55 && s3a.feeYuan() == 4, "测试3a 标准座55分钟 -> 4元");
    s3a.show();
    StudySession s3b(202, "李同学", SeatType::Quiet, Time(9, 0));
    bool ok3b = s3b.finish(Time(10, 31));
    check(ok3b && s3b.durationMinutes() == 91 && s3b.feeYuan() == 12, "测试3b 安静座91分钟 -> 12元");
    s3b.show();
    StudySession s4a(301, "A", SeatType::Standard, Time(10, 0));
    s4a.finish(Time(10, 30));
    check(s4a.durationMinutes() == 30 && s4a.feeYuan() == 2, "测试4a 标准座30分钟 -> 2元");
    s4a.show();
    StudySession s4b(302, "B", SeatType::Standard, Time(10, 0));
    s4b.finish(Time(10, 31));
    check(s4b.durationMinutes() == 31 && s4b.feeYuan() == 4, "测试4b 标准座31分钟 -> 4元");
    s4b.show();
    StudySession s5(501, "C", SeatType::Standard, Time(9, 0));
    bool early = s5.finish(Time(8, 30));
    bool equal = s5.finish(Time(9, 0));
    bool legal = s5.finish(Time(9, 40));
    check(!early && !equal && legal && s5.isFinished() && s5.durationMinutes() == 40 && s5.feeYuan() == 4, "测试5 前两次false；合法结束true，40分钟/4元");
    s5.show();
    StudySession s6(601, "D", SeatType::Standard, Time(9, 0));
    s6.finish(Time(9, 40));
    int oldDuration = s6.durationMinutes();
    int oldFee = s6.feeYuan();
    bool again = s6.finish(Time(10, 0));
    check(!again && s6.durationMinutes() == oldDuration && s6.feeYuan() == oldFee, "测试6 重复结算返回false；原费用和时长保持不变");
    s6.show();
    StudySession findArray[3] =
    {
        StudySession(101, "张同学", SeatType::Standard, Time(8, 10)),
        StudySession(202, "李同学", SeatType::Quiet, Time(9, 0)),
        StudySession(303, "Chen Ming", SeatType::Standard, Time(10, 0))
    };
    check(findById(findArray, 3, 101) == &findArray[0], "测试7a 查找101返回首元素地址");
    check(findById(findArray, 3, 303) == &findArray[2], "测试7b 查找303返回末元素地址");
    check(findById(findArray, 3, 999) == nullptr, "测试7c 查找999返回nullptr");
    StudySession pointerArray[2] =
    {
        StudySession(101, "张同学", SeatType::Standard, Time(8, 10)),
        StudySession(202, "李同学", SeatType::Quiet, Time(9, 0))
    };
    StudySession* p101 = findById(pointerArray, 2, 101);
    bool ok8 = (p101 != nullptr) && p101->finish(Time(9, 5));
    check(ok8 && pointerArray[0].isFinished() && pointerArray[0].feeYuan() == 4 && !pointerArray[1].isFinished() && pointerArray[1].feeYuan() == 0, "测试8 通过101指针结算，records[0]改变，其余不变");
    pointerArray[0].show();
    pointerArray[1].show();
    StudySession demo[3] =
    {
        StudySession(101, "张同学", SeatType::Standard, Time(8, 10)),
        StudySession(202, "李同学", SeatType::Quiet, Time(9, 0)),
        StudySession(303, "Chen Ming", SeatType::Standard, Time(10, 0))
    };
    demo[0].finish(Time(9, 5));
    demo[1].finish(Time(10, 31));
    check(countFinished(demo, 3) == 2 && totalFee(demo, 3) == 16, "测试9a 演示数据：已结束2条，总费用16元");
    check(countFinished(demo, 0) == 0 && totalFee(demo, 0) == 0, "测试9b n为0时两项统计均为0");
    cout << "演示数据记录：" << endl;
    for (int i = 0; i < 3; ++i)
    {
        demo[i].show();
    }
    cout << "汇总：已结束" << countFinished(demo, 3) << "条，使用中" << (3 - countFinished(demo, 3)) << "条，总费用" << totalFee(demo, 3) << "元" << endl;
    StudySession arr10[2] =
    {
        StudySession(101, "张同学", SeatType::Standard, Time(8, 10)),
        StudySession(202, "李同学", SeatType::Quiet, Time(9, 0))
    };
    StudySession backup = arr10[0];
    arr10[0].finish(Time(9, 5));
    backup.finish(Time(8, 40));
    check(arr10[0].durationMinutes() == 55 && arr10[0].feeYuan() == 4 && backup.durationMinutes() == 30 && backup.feeYuan() == 2, "测试10a 原记录55分钟/4元，backup 30分钟/2元");
    check(totalFee(arr10, 2) == 4, "测试10b backup不加入原数组汇总");
    arr10[0].show();
    backup.show();
    arr10[1].show();
    StudySession nameSession(11, "", SeatType::Standard, Time(8, 0));
    nameSession.setName("Chen Ming");
    check(nameSession.getName() == "Chen Ming", "测试11 姓名Chen Ming空格保留");
    cout << "姓名显示：";
    nameSession.show();
}
int main()
{
    cout << boolalpha;
    runRequiredTests();
    cout << "\n必做测试通过：" << passedTests << "/" << totalTests << endl;
    return passedTests == totalTests ? 0 : 1;
}
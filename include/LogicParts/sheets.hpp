/* NOTE
 * 这个文件主要是用于存储一些表单（枚举-表单项对）
 * 目前已经有这些表单（都已经包在对应的命名空间中）
 * 干员星级-对应职称表
 * 体检评级-对应等级表
 * 大多数的表应该是常量表
 * 
 * 本头文件开始使用 if-end 方式保护头文件多次包含
 */

# ifndef SHEETS_HPP
# define SHEETS_HPP

# include <QString>
# include <QList>

// 干员星级表------------------------------------BEGIN
namespace level{
enum Code{
    UNDEFINED = 0,
    machine = 1,
    reday = 2,
    formal = 3,
    elite = 4,
    experienced = 5,
    eliteExp = 6,
};


inline const QList<QString> CodeList {
    QStringLiteral("未定义"),
    QStringLiteral("支援机械"),
    QStringLiteral("预备干员"),
    QStringLiteral("正式干员"),
    QStringLiteral("精英干员"),
    QStringLiteral("资深干员"),
    QStringLiteral("高级资深干员")
};

}
// -----------------------------------------------END

// 体检评级表-------------------------------------BEGIN
namespace health{
enum ExamGrade{
    lacking = 0,
    bad = 1,
    normal = 2,
    std = 3,
    exellent = 4,
    elite = 5,
};

inline const QList<QString> GradeList{
    "缺陷",
    "较差",
    "普通",
    "标准",
    "优良",
    "卓越"
};
}// 命名空间结束-----------------------------------------END

# endif

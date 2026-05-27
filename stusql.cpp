#include "stusql.h"
#include<QSqlDatabase>
#include<QMessageBox>
#include<QSqlQuery>
#include<QSqlError>
#include<QtDebug>
#include<QCoreApplication>

stuSql *stuSql::ptrstuSql=nullptr;

stuSql::stuSql(QObject *parent)
    : QObject{parent}
{
    // // StuInfo s;
    // // s.name="张三";
    // // for(int i=0;i<10;i++){
    // //         addStu(s);
    // // }

    // // getStuCnt();

    // // getPageStu(2,3);

    // // delStu(18);

    // //clearStuTable();

    // StuInfo s;
    // s.id=8;
    // s.name="dd";
    // UpdateStuInfo(s);

    // // UserInfo info;
    // // info.username="xiaoyu";
    // // info.password="123457";
    // // info.aut="admin";

    // // AddUser(info);
    // // AddUser(info);
    // // auto l=getAllUser();
    // // qDebug()<<isExit("xiaoyu");
    // // info.password="666";
    // // updateuserAut(info);
    // // delUser("xiaoyu");
}

void stuSql::init()
{
    if(QSqlDatabase::drivers().isEmpty())
        qDebug()<<"No database drivers found";

    m_db=QSqlDatabase::addDatabase("QSQLITE");

#if 1
    //输出
    auto str=QCoreApplication::applicationDirPath()+"/data.db";
    qDebug()<<str;
#endif

    m_db.setDatabaseName(str);

    if(!m_db.open())
        qDebug()<<"db not open"<<m_db.lastError().text();;


}



//查询所有学生的数量
quint32 stuSql::getStuCnt()
{
    QSqlQuery sql(m_db);
    sql.exec("select count(id) from student;");
    quint32 uiCnt=0;
    while(sql.next()){
        uiCnt=sql.value(0).toUInt();
    }
    return uiCnt;

}

//查询第几页学生数据
QList<StuInfo> stuSql::getPageStu(quint32 page, quint32 uiCnt)
{
    QList<StuInfo> l;
    QSqlQuery sql(m_db);
    QString strsql=QString("select * from student order by id limit %1 offset %2").
                     arg(uiCnt).arg(page*uiCnt);
    sql.exec(strsql);

    StuInfo info;
    while(sql.next()){
        info.id=sql.value(0).toUInt();
        info.name=sql.value(1).toString();
        info.age=sql.value(2).toUInt();
        info.grade=sql.value(3).toUInt();
        info.uiclass=sql.value(4).toUInt();
        info.studentid=sql.value(5).toUInt();
        info.phone=sql.value(6).toString();
        info.wechat=sql.value(7).toString();
        l.push_back(info);
    }
    return l;

}

//增加学生
bool stuSql::addStu(StuInfo info)
{
    QSqlQuery sql(m_db);
    QString strSql=QString("insert into student values(null,'%1',%2,%3,%4,%5,'%6','%7');").
                     arg(info.name).arg(info.age).arg(info.grade).arg(info.uiclass).
                     arg(info.studentid).arg(info.phone).arg(info.wechat);

    return sql.exec(strSql);

}

bool stuSql::addStu(QList<StuInfo> l)
{
    QSqlQuery sql(m_db);
    m_db.transaction();
    for(auto info:l){
        QString strSql=QString("insert into student values(null,'%1',%2,%3,%4,%5,'%6','%7');").
                         arg(info.name).arg(info.age).arg(info.grade).arg(info.uiclass).
                         arg(info.studentid).arg(info.phone).arg(info.wechat);
        sql.exec(strSql);
    }

    m_db.commit();

    return true;

}

//删除学生
bool stuSql::delStu(int id)
{
    QSqlQuery sql(m_db);

    QString sqlStr=QString("delete from student where id=%1").arg(id);
    qDebug()<<"执行删除SQL："<<sqlStr;

    bool ret=sql.exec(sqlStr);
    if(!ret){
        qDebug()<<"删除失败:"<<sql.lastError().text();
    }else{
        qDebug()<<"删除成功，影响行数:"<<sql.numRowsAffected();
    }

    return ret;
}

   //清空学生表
bool stuSql::clearStuTable()
{
    QSqlQuery sql(m_db);
    sql.exec(QString("delete from student "));

    return sql.exec("DELETE FROM sqlite_sequence where name='student';");

}

 //修改学生
bool stuSql::UpdateStuInfo(StuInfo info)
{
    QSqlQuery sql(m_db);
    QString strSql=QString("update student set name='%1',age=%2,grade=%3,class=%4,"
                             "studentid=%5,phone='%6',wechat='%7' where id=%8").
                     arg(info.name).arg(info.age).arg(info.grade).arg(info.uiclass).
                     arg(info.studentid).arg(info.phone).arg(info.wechat).arg(info.id);


    return sql.exec(strSql);
}

//查询所有用户
QList<UserInfo> stuSql::getAllUser()
{
    QList<UserInfo> l;
    QSqlQuery sql(m_db);
    sql.exec("select * from username");

    UserInfo info;
    while(sql.next()){
        info.username=sql.value(0).toString();
        info.password=sql.value(1).toString();
        info.aut=sql.value(2).toString();
        l.push_back(info);
    }
    return l;
}

//查询用户名是否存在
bool stuSql::isExit(QString strUser)
{
    QSqlQuery sql(m_db);
    sql.exec(QString("select * from username where username='%1'").arg(strUser));
    return sql.next();

}

//更新用户信息
bool stuSql::updateuserAut(UserInfo info)
{
    QSqlQuery sql(m_db);
    QString strSql=QString("update username set password='%1',auth='%2' where username='%3';").
                     arg(info.password).arg(info.aut).arg(info.username);
    return sql.exec(strSql);
}

 //添加单个用户
bool stuSql::AddUser(UserInfo info)
{
    QSqlQuery sql(m_db);
    QString strSql=QString("insert into username values('%1','%2','%3')").
                     arg(info.username).arg(info.password).arg(info.aut);
    return sql.exec(strSql);

}

 //删除单个用户
bool stuSql::delUser(QString strUserName)
{
    QSqlQuery sql(m_db);
    return sql.exec(QString("delete from username where username='%1';").arg(strUserName));
}



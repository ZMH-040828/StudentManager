#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QCoreApplication>
#include <QFile>
#include <QKeyEvent>
#include<QIODevice>
#include<QString>
#include<QRandomGenerator>
#include<QDebug>
#include<QAbstractItemView>
#include<QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    ,m_ptrStuSql(nullptr)
{
    ui->setupUi(this);


    // 手动连接所有按钮
    connect(ui->btn_del, &QPushButton::clicked, this, &MainWindow::on_btn_del_clicked);
    connect(ui->btn_search, &QPushButton::clicked, this, &MainWindow::on_btn_search_clicked);
    connect(ui->btn_add, &QPushButton::clicked, this, &MainWindow::on_btn_add_clicked);
    connect(ui->btn_update, &QPushButton::clicked, this, &MainWindow::on_btn_update_clicked);
    connect(ui->btn_clear, &QPushButton::clicked, this, &MainWindow::on_btn_clear_clicked);
    connect(ui->btn_exit, &QPushButton::clicked, this, &MainWindow::on_btn_exit_clicked);
    connect(ui->btn_simulation, &QPushButton::clicked, this, &MainWindow::on_btn_simulation_clicked);


    // QFile fread;
    // fread.setFileName(":/res/stuqss.css.txt");
    // fread.open(QIODevice::ReadOnly);
    // QString strQss=fread.readAll();
    // this->setStyleSheet(strQss);
    // m_dlgLogin.setStyleSheet(strQss);
    // fread.close();


    // 加载样式表（使用绝对路径，不依赖资源文件）
    QFile fread;
    QString strPath = QCoreApplication::applicationDirPath() + "/stuqss.css.txt";
    fread.setFileName(strPath);

    if(fread.open(QIODevice::ReadOnly)) {
        QString strQss = fread.readAll();
        this->setStyleSheet(strQss);
        m_dlgLogin.setStyleSheet(strQss);
        fread.close();
        qDebug() << "样式表加载成功";
    } else {
        qDebug() << "样式表加载失败，路径:" << strPath;
    }



    m_dlgLogin.show();

    connect(&m_dlgLogin,&Page_Login::sendLoginSuccess,this,[&](){
        this->show();
    });

    ui->treeWidget->setColumnCount(1);


    //设置顶层列
    QTreeWidgetItem *p=new QTreeWidgetItem(ui->treeWidget,QStringList("学生信息管理系统"));
    ui->treeWidget->addTopLevelItem(p);

    //设置子列
    QTreeWidgetItem *p1=new QTreeWidgetItem(p);
    p1->setText(0,"学生管理");

    //设置子列
    QTreeWidgetItem *p2=new QTreeWidgetItem(p,QStringList("管理员管理"));
    //p2->setText(0,"管理员管理");

    p->addChild(p1);
    p->addChild(p2);

    //这是将所有节点全都展开，如果注释掉，运行结果则是所有节点是折叠起来的
    //ui->treeWidget->expandAll();

    ui->stackedWidget->setCurrentIndex(0);

    m_ptrStuSql=stuSql::getinstance();
    m_ptrStuSql->init();

    m_lNames<<"温欣桦";
    m_lNames<<"王诗铭";
    m_lNames<<"许宜辰";
    m_lNames<<"林孟哲";
    m_lNames<<"黄善宇";
    m_lNames<<"王怡贵";
    m_lNames<<"许淑玫";
    m_lNames<<"张学玉";
    m_lNames<<"黄美珍";
    m_lNames<<"陈佳心";
    m_lNames<<"宋其琪";
    m_lNames<<"陈致昀";
    m_lNames<<"王建福";
    m_lNames<<"刘莹睿";
    m_lNames<<"陈正莲";
    m_lNames<<"冯萱雨";
    m_lNames<<"金淑敏";
    m_lNames<<"宋廷意";

    updateTable();


}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    if(event->key()==Qt::Key_F6){
        QFile f;
        auto str=QCoreApplication::applicationDirPath();
        f.setFileName(str+"/stuqss.css.txt");

        f.open(QIODevice::ReadOnly);
        QString str1=f.readAll();
        this->setStyleSheet(str1);
        m_dlgLogin.setStyleSheet(str1);

    }


}

void MainWindow::on_btn_exit_clicked()
{
    exit(0);
}


void MainWindow::on_btn_simulation_clicked()
{
    //制作一千条学生数据
    QRandomGenerator g,c;
    g.seed(0);
    c.seed(0);

    QList<StuInfo> l;

    for(int i=0;i<m_lNames.size();i++){
        auto grade=g.bounded(7,10);
        auto uiclass=c.bounded(1,8);

        StuInfo info;
        info.name=m_lNames[i];
        if(i%3){
            info.age=16;
        }
        if(i%7){
            info.age=17;
        }
        if(i%2){
            info.age=18;
        }

        info.grade=grade;
        info.uiclass=uiclass;
        info.studentid=i;
        info.phone="12345678912";
        info.wechat="12345678912";

        l.append(info);

    }

    m_ptrStuSql->addStu(l);
    updateTable();
}

void MainWindow::on_btn_add_clicked()
{

    m_dlgAddStu.setType(true);
    m_dlgAddStu.exec();
    updateTable();
}


void MainWindow::on_btn_clear_clicked()
{
    m_ptrStuSql->clearStuTable();
    updateTable();
}

void MainWindow::updateTable()
{
    ui->tableWidget->clearContents();

    ui->tableWidget->setRowCount(0);

    ui->tableWidget->setColumnCount(9);
    QStringList l;
    l<<"序号"<<"id"<<"姓名"<<"年龄"<<"年级"<<"班级"<<"学号"<<"电话"<<"微信";
    ui->tableWidget->setHorizontalHeaderLabels(l);


    //只选中行
    ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);

    auto cnt=m_ptrStuSql->getStuCnt();
    ui->lb_cnt->setText(QString("学生数量:%1").arg(cnt));
    QList<StuInfo> lStudents=m_ptrStuSql->getPageStu(0,cnt);

    ui->tableWidget->setRowCount(lStudents.size());
    for(int i=0;i<lStudents.size();i++){
        ui->tableWidget->setItem(i,0,new QTableWidgetItem(QString::number(i)));
        ui->tableWidget->setItem(i,1,new QTableWidgetItem(QString::number(lStudents[i].id)));
        ui->tableWidget->setItem(i,2,new QTableWidgetItem(lStudents[i].name));
        ui->tableWidget->setItem(i,3,new QTableWidgetItem(QString::number(lStudents[i].age)));
        ui->tableWidget->setItem(i,4,new QTableWidgetItem(QString::number(lStudents[i].grade)));
        ui->tableWidget->setItem(i,5,new QTableWidgetItem(QString::number(lStudents[i].uiclass)));
        ui->tableWidget->setItem(i,6,new QTableWidgetItem(QString::number(lStudents[i].studentid)));
        ui->tableWidget->setItem(i,7,new QTableWidgetItem(lStudents[i].phone));
        ui->tableWidget->setItem(i,8,new QTableWidgetItem(lStudents[i].wechat));
    }

}



void MainWindow::on_btn_del_clicked()
{
    qDebug() << "========== 点击了【删除】按钮 ==========";

    int i=ui->tableWidget->currentRow();
    if(i>=0){
        int id=ui->tableWidget->item(i,1)->text().toUInt();
        m_ptrStuSql->delStu(id);
        updateTable();
        QMessageBox::information(nullptr,"信息","删除成功");
    }


}


void MainWindow::on_btn_update_clicked()
{
    StuInfo info;
    int i=ui->tableWidget->currentRow();
    if(i>=0){
        info.id=ui->tableWidget->item(i,1)->text().toUInt();
        info.name=ui->tableWidget->item(i,2)->text();
        info.age=ui->tableWidget->item(i,3)->text().toUInt();
        info.grade=ui->tableWidget->item(i,4)->text().toUInt();
        info.uiclass=ui->tableWidget->item(i,5)->text().toUInt();
        info.studentid=ui->tableWidget->item(i,6)->text().toUInt();
        info.phone=ui->tableWidget->item(i,7)->text();
        info.wechat=ui->tableWidget->item(i,8)->text();

        m_dlgAddStu.setType(false,info);
        m_dlgAddStu.exec();
    }

    updateTable();

}


void MainWindow::on_btn_search_clicked()
{

    QString strFilter=ui->le_search->text();
    if(strFilter.isEmpty()){
        QMessageBox::information(nullptr,"警告","名字筛选为空");
        updateTable();
        return;
    }

    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);
    ui->tableWidget->setColumnCount(9);
    QStringList l;
    l<<"序号"<<"id"<<"姓名"<<"年龄"<<"年级"<<"班级"<<"学号"<<"电话"<<"微信";
    ui->tableWidget->setHorizontalHeaderLabels(l);


    auto cnt=m_ptrStuSql->getStuCnt();
    ui->lb_cnt->setText(QString("学生数量:%1").arg(cnt));
    QList<StuInfo> lStudents=m_ptrStuSql->getPageStu(0,cnt);


    int index=0;
    for(int i=0;i<lStudents.size();i++){

        if(!lStudents[i].name.contains(strFilter)){
            continue;

        }

        ui->tableWidget->setItem(index,0,new QTableWidgetItem(QString::number(index+1)));
        ui->tableWidget->setItem(index,1,new QTableWidgetItem(QString::number(lStudents[i].id)));
        ui->tableWidget->setItem(index,2,new QTableWidgetItem(lStudents[i].name));
        ui->tableWidget->setItem(index,3,new QTableWidgetItem(QString::number(lStudents[i].age)));
        ui->tableWidget->setItem(index,4,new QTableWidgetItem(QString::number(lStudents[i].grade)));
        ui->tableWidget->setItem(index,5,new QTableWidgetItem(QString::number(lStudents[i].uiclass)));
        ui->tableWidget->setItem(index,6,new QTableWidgetItem(QString::number(lStudents[i].studentid)));
        ui->tableWidget->setItem(index,7,new QTableWidgetItem(lStudents[i].phone));
        ui->tableWidget->setItem(index,8,new QTableWidgetItem(lStudents[i].wechat));

        index++;
    }

    ui->tableWidget->setRowCount(index);

}


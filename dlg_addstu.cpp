#include "dlg_addstu.h"
#include "ui_dlg_addstu.h"
#include"stusql.h"
#include<QMessageBox>

Dlg_AddStu::Dlg_AddStu(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dlg_AddStu)
{
    ui->setupUi(this);
}

Dlg_AddStu::~Dlg_AddStu()
{
    delete ui;
}

void Dlg_AddStu::setType(bool isAdd,StuInfo info)
{
    m_isAdd=isAdd;
    m_info=info;
    ui->le_name->setText(m_info.name);
    ui->sb_age->setValue(m_info.age);
    ui->le_grade->setText(QString::number(m_info.grade));
    ui->le_class->setText(QString::number(m_info.uiclass));
    ui->le_studentid->setText(QString::number(m_info.studentid));
    ui->le_phone->setText(m_info.phone);
    ui->le_wechat->setText(m_info.wechat);

}

void Dlg_AddStu::on_btn_save_clicked()
{
    StuInfo info;
    auto ptr=stuSql::getinstance();

    info.name=ui->le_name->text();
    info.age=ui->sb_age->text().toInt();
    info.grade=ui->le_grade->text().toInt();
    info.uiclass=ui->le_class->text().toInt();
    info.studentid=ui->le_studentid->text().toInt();
    info.phone=ui->le_phone->text();
    info.wechat=ui->le_wechat->text();


    if(!m_isAdd){
        info.id=m_info.id;
    }

    if(m_isAdd){
         ptr->addStu(info);
    }else{
        ptr->UpdateStuInfo(info);
    }

    QMessageBox::information(nullptr,"信息","存储成功");

    this->hide();

}


void Dlg_AddStu::on_btn_cancel_clicked()
{
    this->hide();
}


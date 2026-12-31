#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "modelloader.h"
#include "log.h"

#include <QApplication>
#include <QFileDialog>
#include <QFileInfo>
#include <QMessageBox>
#include <QStatusBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    //connect log
    connect(&Log::instance(), &Log::messageLogged,ui->logOutput, &QPlainTextEdit::appendPlainText);

    InitUi();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::InitUi()
{
    LoadStyleFile();
}

void MainWindow::LoadStyleFile()
{
    QFile theme(":/style/tech-blue.qss");
    if (theme.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qApp->setStyleSheet(QString::fromUtf8(theme.readAll()));
    } else {
        qWarning() << "Could not load theme:" << theme.errorString();
        Log::warning(tr("主题加载失败：%1").arg(theme.errorString()));
    }
}

void MainWindow::on_pushButton_open_model_clicked()
{
    const QString path = QFileDialog::getOpenFileName(
        this, tr("导入模型"), QString(), tr("二进制 STL 模型 (*.stl *.STL)"));
    if (path.isEmpty())
        return;

    Model model;
    QString error;
    if (!ModelLoader::loadStl(path, model, error)) {
        Log::error(tr("导入 %1 失败：%2").arg(QFileInfo(path).fileName(), error));
        QMessageBox::warning(this, tr("导入失败"), error);
        return;
    }
    const QString summary = tr("%1  ·  %2 个三角形")
        .arg(QFileInfo(path).fileName()).arg(model.vertices.size() / 3);
    statusBar()->showMessage(summary);
    Log::info(tr("已导入 %1").arg(summary));
    ui->widget_sim->setModel(model);
}

void MainWindow::on_pushButton_import_ur5e_clicked()
{
    Model robot;
    QString error;
    if (!ModelLoader::loadUr5e(robot, error)) {
        Log::error(tr("UR5e 整机导入失败：%1").arg(error));
        return;
    }
    ui->widget_sim->setModel(robot);
    Log::info(tr("已导入 UR5e 整机，共 %1 个三角形").arg(robot.vertices.size() / 3));
}


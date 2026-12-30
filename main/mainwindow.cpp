#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "modelloader.h"

#include <QApplication>
#include <QFileDialog>
#include <QFileInfo>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    InitUi();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::InitUi()
{
    LoadStyleFile();
    InitButton();
}

void MainWindow::InitButton()
{
    connect(ui->widget_sim, &GLView::renderError, this, [this](const QString &message) {
        statusBar()->showMessage(message);
    });
}

void MainWindow::LoadStyleFile()
{
    QFile theme(":/style/tech-blue.qss");
    if (theme.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qApp->setStyleSheet(QString::fromUtf8(theme.readAll()));
    } else {
        qWarning() << "Could not load theme:" << theme.errorString();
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
        QMessageBox::warning(this, tr("导入失败"), error);
        return;
    }
    statusBar()->showMessage(tr("%1  ·  %2 个三角形")
                             .arg(QFileInfo(path).fileName()).arg(model.vertices.size() / 3));
    ui->widget_sim->setModel(model);
}


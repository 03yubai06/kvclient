#include "mainwindow.h"

#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), socket_(new QTcpSocket(this)) {
    setWindowTitle("KV 管理客户端");
    resize(600, 500);

    // 连接设置区
    auto* connLayout = new QHBoxLayout;
    connLayout->addWidget(new QLabel("服务器:"));
    hostEdit_ = new QLineEdit("127.0.0.1");
    connLayout->addWidget(hostEdit_);
    connLayout->addWidget(new QLabel("端口:"));
    portEdit_ = new QLineEdit("9999");
    portEdit_->setFixedWidth(70);
    connLayout->addWidget(portEdit_);
    connectBtn_ = new QPushButton("连接");
    connLayout->addWidget(connectBtn_);
    statusLabel_ = new QLabel("未连接");
    connLayout->addWidget(statusLabel_);

    // 命令输入区
    auto* cmdLayout = new QHBoxLayout;
    cmdLayout->addWidget(new QLabel("命令:"));
    commandEdit_ = new QLineEdit;
    commandEdit_->setPlaceholderText("输入命令，如 SET name bai");
    cmdLayout->addWidget(commandEdit_);
    sendBtn_ = new QPushButton("发送");
    cmdLayout->addWidget(sendBtn_);

    // 输出区
    output_ = new QTextEdit;
    output_->setReadOnly(true);

    // 主布局
    auto* central = new QWidget;
    auto* mainLayout = new QVBoxLayout;
    mainLayout->addLayout(connLayout);
    mainLayout->addLayout(cmdLayout);
    mainLayout->addWidget(output_, 1);   // 占剩余空间
    central->setLayout(mainLayout);
    setCentralWidget(central);

    // 连接信号
    connect(connectBtn_, &QPushButton::clicked, this, &MainWindow::onConnect);
    connect(sendBtn_, &QPushButton::clicked, this, &MainWindow::onSendCommand);
    connect(socket_, &QTcpSocket::connected, this, &MainWindow::onConnected);
    connect(socket_, &QTcpSocket::disconnected, this, &MainWindow::onDisconnected);
    connect(socket_, &QTcpSocket::readyRead, this, &MainWindow::onReadyRead);
    connect(socket_, &QAbstractSocket::errorOccurred, this, &MainWindow::onError);

    sendBtn_->setEnabled(false);
}

MainWindow::~MainWindow() {}

void MainWindow::onConnect() {
    if (connected_) {
        socket_->disconnectFromHost();
        return;
    }
    socket_->connectToHost(hostEdit_->text(), portEdit_->text().toUShort());
    statusLabel_->setText("正在连接...");
}

void MainWindow::onConnected() {
    connected_ = true;
    statusLabel_->setText("已连接");
    connectBtn_->setText("断开");
    sendBtn_->setEnabled(true);
    output_->append("已连接到服务器");
}

void MainWindow::onDisconnected() {
    connected_ = false;
    statusLabel_->setText("未连接");
    connectBtn_->setText("连接");
    sendBtn_->setEnabled(false);
    output_->append("已断开连接");
}

void MainWindow::onSendCommand() {
    QString cmd = commandEdit_->text().trimmed();
    if (cmd.isEmpty()) return;

    QString line = cmd + "\r\n";   // 服务器协议：\r\n 结尾
    socket_->write(line.toUtf8());
    output_->append(">>> " + cmd);
    commandEdit_->clear();
}

void MainWindow::onReadyRead() {
    QByteArray data = socket_->readAll();
    output_->append("<<< " + QString::fromUtf8(data));
}

void MainWindow::onError() {
    output_->append("错误: " + socket_->errorString());
    statusLabel_->setText("连接失败");
}

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTcpSocket>

QT_BEGIN_NAMESPACE
class QLineEdit;
class QPushButton;
class QTextEdit;
class QLabel;
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onConnect();
    void onSendCommand();
    void onConnected();
    void onDisconnected();
    void onReadyRead();
    void onError();

private:
    QLineEdit* hostEdit_;
    QLineEdit* portEdit_;
    QLineEdit* commandEdit_;
    QTextEdit* output_;
    QPushButton* connectBtn_;
    QPushButton* sendBtn_;
    QLabel* statusLabel_;
    QTcpSocket* socket_;
    bool connected_ = false;
};

#endif

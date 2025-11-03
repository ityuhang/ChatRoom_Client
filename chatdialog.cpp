#include "chatdialog.h"
#include "ui_chatdialog.h"

ChatDialog::ChatDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ChatDialog)
{
    ui->setupUi(this);

    //ui->btnSend->setEnable(false);

    m_sock = new QTcpSocket(this);

    connect(m_sock, &QTcpSocket::connected, this, &ChatDialog::connectSuccess);
    connect(m_sock, QOverload<QAbstractSocket::SocketError>::of(&QTcpSocket::error), this, &ChatDialog::errorHanlder);
    connect(m_sock, &QTcpSocket::readyRead, this, &ChatDialog::recvMsg);

    ui->plainTextEdit->appendPlainText("[系统] 正在连接服务器，请稍候...\n\n");

    m_sock->connectToHost("39.105.15.22", 8879);
}

ChatDialog::~ChatDialog()
{
    delete ui;
}

void ChatDialog::connectSuccess()
{
    ui->plainTextEdit->appendPlainText("[系统] 服务器连接成功！\n\n");
    //ui->btnSend->setEnable(true);
}

void ChatDialog::errorHanlder(QAbstractSocket::SocketError socketError)
{
    ui->plainTextEdit->appendPlainText("[系统] 服务器连接失败！\n\n");
}



void ChatDialog::on_btnSend_clicked()
{
    QString msg = ui->sendText->toPlainText();

    m_sock->write(msg.toUtf8());
}

void ChatDialog::recvMsg()
{
    QByteArray data = m_sock->readAll();

    ui->plainTextEdit->appendPlainText(QString::fromUtf8(data));
}

#ifndef LOGGING_LOG_H
#define LOGGING_LOG_H

#include <QObject>
#include <QString>

class Log final : public QObject
{
    Q_OBJECT

public:
    static Log &instance();
    static void info(const QString &message);
    static void warning(const QString &message);
    static void error(const QString &message);

signals:
    void messageLogged(const QString &line);

private:
    Log() = default;
    static void write(const QString &level, const QString &message);
};

#endif // LOGGING_LOG_H

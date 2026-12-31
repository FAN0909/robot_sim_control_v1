#include "log.h"

#include <QTime>

Log &Log::instance()
{
    static Log log;
    return log;
}

void Log::info(const QString &message)
{
    write(QStringLiteral("INFO"), message);
}

void Log::warning(const QString &message)
{
    write(QStringLiteral("WARN"), message);
}

void Log::error(const QString &message)
{
    write(QStringLiteral("ERROR"), message);
}

void Log::write(const QString &level, const QString &message)
{
    const QString time = QTime::currentTime().toString(QStringLiteral("HH:mm:ss"));
    emit instance().messageLogged(QStringLiteral("[%1] [%2] %3").arg(time, level, message));
}

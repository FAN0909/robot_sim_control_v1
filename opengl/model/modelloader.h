#ifndef MODELLOADER_H
#define MODELLOADER_H

#include <QString>

struct Model;

class ModelLoader
{
public:
    // 成功时替换 model，失败时返回可显示给用户的原因。
    static bool loadStl(const QString &path, Model &model, QString &error);
    static bool loadUr5e(Model &model, QString &error);
};

#endif // MODELLOADER_H

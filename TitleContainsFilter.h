#ifndef TITLECONTAINSFILTER_H
#define TITLECONTAINSFILTER_H

#include "RecipeFilter.h"
#include <QString>

class TitleContainsFilter : public RecipeFilter {
public:
    explicit TitleContainsFilter(const QString& substring) : substring(substring) {}
    bool matches(const Recipe& recipe) const override {
        return recipe.getTitle().contains(substring, Qt::CaseInsensitive);
    }

private:
    QString substring;
};

#endif // TITLECONTAINSFILTER_H

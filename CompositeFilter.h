#ifndef COMPOSITEFILTER_H
#define COMPOSITEFILTER_H

#include "RecipeFilter.h"
#include <QVector>
#include <memory>

class CompositeFilter : public RecipeFilter {
public:
    explicit CompositeFilter(bool useAndLogic) : useAnd(useAndLogic) {}

    void addFilter(std::shared_ptr<RecipeFilter> sub) {
        subFilters.append(sub);
    }

    bool matches(const Recipe& recipe) const override {
        if (subFilters.isEmpty()) return true;
        if (useAnd) {
            for (const auto& f : subFilters) {
                if (!f->matches(recipe)) return false;
            }
            return true;
        } else {
            for (const auto& f : subFilters) {
                if (f->matches(recipe)) return true;
            }
            return false;
        }
    }

private:
    bool useAnd;
    QVector<std::shared_ptr<RecipeFilter>> subFilters;
};

#endif

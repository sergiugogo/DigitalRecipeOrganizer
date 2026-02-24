#ifndef COURSETYPEFILTER_H
#define COURSETYPEFILTER_H

#include "RecipeFilter.h"

class CourseTypeFilter : public RecipeFilter {
public:
    explicit CourseTypeFilter(CourseType course) : course(course) {}
    bool matches(const Recipe& recipe) const override {
        return recipe.getCourseType() == course;
    }

private:
    CourseType course;
};

#endif // COURSETYPEFILTER_H

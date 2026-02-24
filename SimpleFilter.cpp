#include "SimpleFilter.h"

SimpleFilter::SimpleFilter(const QString &mealType, const QString &courseType)
    : mealType(mealType), courseType(courseType)
{
}

bool SimpleFilter::matches(const Recipe &recipe) const {
    bool mealMatch = mealType.isEmpty() || mealType == recipe.getMealTypeAsString();
    bool courseMatch = courseType.isEmpty() || courseType == recipe.getCourseTypeAsString();
    return mealMatch && courseMatch;
}

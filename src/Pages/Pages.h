#pragma once
#include "../ProjectIncludes.h"

bool displayTemplatePage(string categoryName, clsTemplate T);
bool categoryPage(clsCategories& categories, int categoryId);
bool templateSearchPage(clsCategories& categories);
void addCategoryPage(clsCategories& categories);
void editCategoriesPage(clsCategories& categories);
bool categorySearchPage(int categoryId, string categoryName);
void addTemplatePage(clsCategories& categories, int categoryId);
void editTemplatePage(clsCategories& categories, int categoryId);
void templateManagerPage();
bool dailyTrackerPage();
bool dayPage(string date);
void addProblemPage(clsDay& day, clsNeedToUpsolve& upsolve);
void editProblemPage(clsDay& day, clsNeedToUpsolve& upsolve);
void needToUpsolvePage();
void daySearchPage(string date);
bool daysSearchPage();
bool mainTemplateSearchPage(string& query, clsCategories& categories);
bool mainProblemSearchPage(string& query);
void mainSearchPage();
void mainMenuPage();

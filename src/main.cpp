#include "Pages/Pages.h"

int main() {
    init();
    IndexManager.loadIndexes();
    mainMenuPage();
    return 0;
}
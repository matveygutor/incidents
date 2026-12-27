#include "application.h"
#include "seed_data.h"

int main() {
    // Выполняется только при необходимости инициализации тестовой базы данных
    // createSampleDatabase("incidents.bin");
    
    runApplication();
    return 0;
}
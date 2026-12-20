#include "Application.h"

int main()
{
    try{
        Application app;
        app.run();
    }
    catch(...){
        return 1;
    }

    return 0;
}
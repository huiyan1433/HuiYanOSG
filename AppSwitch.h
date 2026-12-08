#ifndef APPSWITCH_H
#define APPSWITCH_H
#include "MeiLin.h"
#include <memory>
#include <iostream>
using namespace std;

class AppSwitch
{
public:
    explicit AppSwitch();
    ~AppSwitch();
private:
    // unique_ptr<MeiLin> m_meiLin;
//    MeiLin* m_meiLin;
  shared_ptr<MeiLin> m_meiLin;
};

#endif // APPSWITCH_H

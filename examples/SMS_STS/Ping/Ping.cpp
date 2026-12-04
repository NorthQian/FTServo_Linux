/*
Ping指令测试:依次对总线上 ID 0~80 的舵机发送Ping指令,检测哪些舵机在线
广播指令只适用于总线只有一个舵机情况
*/

#include <iostream>
#include "SCServo.h"

SMS_STS sms_sts;

#define ID_MIN 0
#define ID_MAX 80

int main(int argc, char **argv)
{
	if(argc<2){
        std::cout<<"argc error!"<<std::endl;
        return 0;
	}
	std::cout<<"serial:"<<argv[1]<<std::endl;
    if(!sms_sts.begin(115200, argv[1])){
        std::cout<<"Failed to init sms/sts motor!"<<std::endl;
        return 0;
    }
	int found = 0;
	for(int id=ID_MIN; id<=ID_MAX; id++){
		int ret = sms_sts.Ping(id);
		if(ret!=-1){
			std::cout<<"ID:"<<ret<<" OK"<<std::endl;
			found++;
		}
	}
	std::cout<<"ID "<<ID_MIN<<"~"<<ID_MAX<<" total found: "<<found<<std::endl;
	sms_sts.end();
	return 1;
}

#include <iostream>
using namespace std;

//class LAN
//{
//public:
//	LAN() {}
//
//	void sendData(int data)
//	{
//		cout << "LAN send: data = " << data << endl;
//	}
//
//private:
//protected:
//};

class LAN {
public:
    int F1, F2; // Наши "файлы" со схемы 13
    LAN() : F1(0), F2(0) {}

    // P1 пишет в F1
    void writeF1(int data) {
        F1 = data;
        cout << "[LAN] P1 writed in F1 value: " << F1 << endl;
    }

    // P2 читает из F1 и пишет в F2
    int readF1() {
        cout << "[LAN] P2 readed from F1 value: " << F1 << endl;
        return F1;
    }

    void writeF2(int data) {
        F2 = data;
        cout << "[LAN] P2 writed result in F2: " << F2 << endl;
    }
    	void sendData(int data)
	{
		cout << "LAN send: data = " << data << endl;
	}
};
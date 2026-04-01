#include <iostream>
#include <string>

using namespace std;


struct Package {
    string packageID;
    string destinationCity;
    int dimensions[3];
    Package* next;
};

struct Courier {
    string courierName;
    string vehicleType;
};


Package* top = NULL;
Courier queueArray[5];
int front = 0, rear = -1, courierCount = 0;



void Arrival() {
    Package* yeni = new Package();
    cout << "Paket ID: "; cin >> yeni->packageID;
    cout << "Sehir: "; cin >> yeni->destinationCity;
    cout << "Boyutlar (En Boy Yukseklik): ";
    cin >> yeni->dimensions[0] >> yeni->dimensions[1] >> yeni->dimensions[2];

    yeni->next = top;
    top = yeni;
    cout << "=> Paket depoya (Stack) eklendi.\n";
}


void CourierRegister() {
    if (courierCount == 5) {
        cout << "=> Hata: Kurye sirasi dolu!\n";
        return;
    }
    rear = (rear + 1) % 5;
    cout << "Kurye Adi: "; cin >> queueArray[rear].courierName;
    cout << "Arac Tipi: "; cin >> queueArray[rear].vehicleType;
    courierCount++;
    cout << "=> Kurye siraya (Queue) girdi.\n";
}


void Dispatch() {
    if (top == NULL || courierCount == 0) {
        cout << "=> Hata: Eslesme icin paket veya kurye eksik!\n";
        return;
    }

    Package* p = top;
    top = top->next;


    string cName = queueArray[front].courierName;
    front = (front + 1) % 5;
    courierCount--;

    cout << "\n>>> ISLEM: " << cName << " kuryesi " << p->packageID << " paketini aldi.\n";
    delete p;
}


void Display() {
    cout << "\n--- MEVCUT DURUM ---" << endl;
    cout << "PAKETLER (Stack): ";
    Package* temp = top;
    while (temp) {
        cout << "[" << temp->packageID << "] ";
        temp = temp->next;
    }
    cout << "\nKURYELER (Queue): ";
    for (int i = 0; i < courierCount; i++) {
        int idx = (front + i) % 5;
        cout << "(" << queueArray[idx].courierName << ") ";
    }
    cout << "\n--------------------\n";
}

int main() {
    int secim;

    while (true) {
        cout << "\n1- Paket Ekle \n2- Kurye Kaydet \n3- Dagitim Yap \n4- Durumu Gor \n5- Cikis\nSeciminiz: ";
        cin >> secim;

        if (secim == 1) Arrival();
        else if (secim == 2) CourierRegister();
        else if (secim == 3) Dispatch();
        else if (secim == 4) Display();
        else if (secim == 5) break;
        else cout << "Gecersiz secim!\n";
    }
    return 0;
}

#include<iostream>
#include<fstream>
#include<sstream>
using namespace std ;

struct servis {
    string model;
    string merek;
    string kendala;
    string montir;
    string namac;
    long long noc;
    servis* next;
};

struct cust{
    string nama;
    int umur;
    string gender;
    long long no;
    string alamat;
    cust* next;
    cust* prev ;
};

cust* headCust = NULL;
servis* semuaServis = NULL ;

cust* cariCust (string nama) {
    cust* bantu = headCust;
    while(bantu != NULL){
        if (bantu -> nama == nama)
            return bantu;
        bantu = bantu -> next;
    }
    return NULL;
}

void tambahCust (string nama, int umur, string gender,long long no,string alamat){
    cust* baru = new cust;
    baru -> nama = nama ;
    baru -> umur = umur ;
    baru -> gender = gender ;
    baru -> no = no ;
    baru -> alamat = alamat ;
    baru -> next = NULL;
    baru -> prev = NULL;

    // if (headCust == NULL ){
    //     headCust = baru ;
    // }
    // else {
    //     cust* bantu = headCust;
    //     while (bantu -> next != NULL)
    //         bantu = bantu -> next;
    //     bantu -> next = baru;
    //     baru -> prev = bantu;
    // }
    if (headCust == NULL ){
    headCust = baru;
    baru->next = baru;
    baru->prev = baru;
}
else {
    cust* tail = headCust->prev;

    tail->next = baru;
    baru->prev = tail;

    baru->next = headCust;
    headCust->prev = baru;
}
}

void simpanCustomer(){
    ofstream file("DataCustomer.txt");
    cust* bantu = headCust;

    while(bantu != NULL){
        file << bantu->nama << "|"
            << bantu->umur << "|"
            << bantu->gender << "|"
            << bantu->no << "|"
            << bantu->alamat << endl;

        bantu = bantu->next;
    }
    file.close();
}

void tambahServisFile(string model, string merek,string kendala, string montir,string namac, long long noc)
{
    servis* baru = new servis;
    baru->model = model;
    baru->merek = merek;
    baru->kendala = kendala;
    baru->montir = montir;
    baru->namac = namac;
    baru->noc = noc;
    baru->next = NULL;

    if (semuaServis == NULL) {
        semuaServis = baru;
    } else {
        servis* bantu = semuaServis;
        while (bantu->next != NULL)
            bantu = bantu->next;
        bantu->next = baru;
    }
}

void simpanServis(){
    ofstream file("DataService.txt");
    servis* bantu = semuaServis;

    while(bantu != NULL){
        file << bantu->model << "|"
            << bantu->merek << "|"
            << bantu->kendala << "|"
            << bantu->montir << "|"
            << bantu->namac << "|"
            << bantu->noc << endl;

        bantu = bantu->next;
    }
    file.close();
}

void loadCustomer(){
    ifstream file("DataCustomer.txt");

    if(!file.is_open())
    return;

    string line;

    while(getline(file, line)){
        stringstream ss(line);
        string nama, umurStr, gender, noStr, alamat;

        getline(ss, nama, '|');
        getline(ss, umurStr, '|');
        getline(ss, gender, '|');
        getline(ss, noStr, '|');
        getline(ss, alamat, '|');

        tambahCust(nama, stoi(umurStr), gender, stoll(noStr), alamat);
    }

    file.close();
}
void loadServis() {

    ifstream file("DataService.txt");

    if(!file.is_open())
    return;

    string line;

    while (getline(file, line)) {

        stringstream ss(line);
        string model, merek, kendala, montir, namac, noStr;

        getline(ss, model, '|');
        getline(ss, merek, '|');
        getline(ss, kendala, '|');
        getline(ss, montir, '|');
        getline(ss, namac, '|');
        getline(ss, noStr, '|');

        tambahServisFile(model, merek, kendala, montir, namac, stoll(noStr));
    }

    file.close();
}

void tambahSS() {
    cin.ignore();
    string model,merek,kendala,montir,nama;

    cout << "Model mobil :";
    getline(cin,model);
    cout << "Merek mobil :";
    getline(cin,merek);
    cout << "Kendala :";
    getline(cin,kendala);
    cout << "Montir :";
    getline (cin,montir);
    cout << "Nama Pelanggan :";
    getline (cin,nama);

    cust* pelanggan = cariCust(nama);

    if (pelanggan == NULL){
        long long no;
        int umur;
        string alamat, gender;

        cout <<"No HP :" ;
        cin >> no;
        cin.ignore();
        cout <<"Alamat :" ;
        getline(cin,alamat);
        cout <<"Umur :" ;
        cin >> umur;
        cin.ignore();
        cout <<"Gender : " ;
        getline(cin,gender);

        tambahCust (nama,umur,gender,no,alamat);
        pelanggan = cariCust(nama);
        
        cout << "Pelanggan baru berhasil terdaftar\n";
    }
    else{
        cout << "pelanggan sudah terdaftar\n";
    }

    servis* baru = new servis ;
    baru -> model = model;
    baru -> merek = merek;
    baru -> kendala = kendala;
    baru -> montir = montir;
    baru -> namac = pelanggan -> nama ;
    baru -> noc = pelanggan -> no ;
    baru -> next = NULL;

    if(semuaServis == NULL){
        semuaServis = baru;
    }
    else {
        servis* bantu = semuaServis;
        while (bantu -> next != NULL)
            bantu = bantu -> next;
        bantu -> next = baru;
    }

simpanCustomer();
simpanServis();

system("pause");
}

void dataSS(){
    cout <<"\n======== Data Service ========\n";

    servis* bantu = semuaServis;

    while(bantu != NULL){
        cout << "==============================================\n";
        cout << " Model Mobil :" << bantu -> model << endl;
        cout << " Merek Mobil :" << bantu -> merek << endl;
        cout << " kendala : " << bantu -> kendala << endl;
        cout << " Montir : " << bantu -> montir << endl;
        cout << " Nama Pelanggan :" << bantu -> namac << endl;
        cout << " No Telp Pelanggan :" << bantu -> noc << endl;
        cout << "==============================================\n";
        bantu = bantu -> next ;
    }

system("pause");
}

void dataCust () {
    if(headCust==NULL)
    return;
    
    cust* current = headCust;
    char menu;

    while (true) {
        cout << "\n========= Data Pelanggan =========\n";
        cout << "Nama : " << current -> nama << endl;
        cout << "Nomer Telepon : " << current -> no << endl;
        cout << "umur: " << current->umur << endl;
        cout << "Gender: " << current -> gender << endl;
        cout << "Alamat: " << current -> alamat << endl;

        cout <<"\n[N]EXT    [P]REVIOUS [E]EXIT\nPilihan :";
        cin >> menu;

        if ((menu == 'N' || menu == 'n') && current -> next != NULL){
            current = current-> next;
        }
        else if ((menu == 'P' || menu == 'p') && current -> prev !=NULL){
            current = current-> prev;
        }
        else if (menu == 'E' || menu == 'e'){
            break;
        }
    }
}

// program utama 
int main () {

loadCustomer();
loadServis();

int menu;
    do{
        cout << "\n====== Welcome To Lognuts ======\n";
        cout << "1. Servis\n";
        cout << "2. Semua Data Pelanggan\n";
        cout << "3. Data Pelanggan\n";
        cout << "4. Keluar\n";
        cout << "Pilihan: ";
        cin >> menu ;

    switch(menu){
        case 1:
            tambahSS();
            break;
        case 2:
            dataSS();
            break;
        case 3:
            dataCust();
            break;
        case 4:
            break;
}
    }
    while (menu != 4);
return 0;
}
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
using namespace std;

struct dataRoti{
	char namaRoti[50];
	int hargaRoti, stokRoti, idRoti;
};
dataRoti rt[50];
int jumlahRoti;

struct invoice{
    char namaRoti[50];
    int hargaRoti, jumlahBeli;
};
invoice inv;

bool Karyawan(){
	char usernameK[50];
	int passwordK;
	cout<<"==================================\n";
	cout<<"	Halo Karyawan\n";
	cout<<" Silahkan login untuk melanjutkan \n";
	cout<<"==================================\n";
	cout<<"Masukkan Username: "; cin>>usernameK;
	cout<<"Masukkan Password: "; cin>>passwordK;
	
	if(strcmp(usernameK,"ana")==0 && passwordK==218){
		cout<<"Login berhasil\n\n";
		return true;
	} else{
		cout<<"Login gagal\n";
		system("pause");
		return false;
	}
} 

int menuKyw(){
	int pilmk;
	cout<<"=========================\n";
	cout<<"	WELCOME BAKER!\n";
	cout<<"=========================\n";
	cout<<"1. Tambah menu roti\n2. Lihat menu roti\n3. Edit menu roti\n4. Logout\n";
	cout<<"Masukkan menu: "; cin>>pilmk;
	return pilmk;
}

void bacaFile(){
    FILE *baker;
    baker=fopen("roti.txt","r");
    jumlahRoti=0;

    if(baker!=NULL){
       while(fscanf(baker,"%d %s %d %d", &rt[jumlahRoti].idRoti, rt[jumlahRoti].namaRoti, &rt[jumlahRoti].hargaRoti, &rt[jumlahRoti].stokRoti)!=EOF){
       jumlahRoti++;
        }
       fclose(baker);
    }
}

void simpanFile(){
    FILE *baker;
    baker=fopen("roti.txt","w");
    for(int i=0;i<jumlahRoti;i++){
        fprintf(baker,"%d %s %d %d\n", rt[i].idRoti, rt[i].namaRoti, rt[i].hargaRoti, rt[i].stokRoti);
    }
    fclose(baker);
}

void tambahMenu(){
	int n;
    FILE *baker;
		cout<<"Masukkan jumlah data roti: "; cin>>n;
		baker = fopen("roti.txt","a");
		for(int i=0;i<n;i++){
			dataRoti r;
			dataRoti *ptr = &r;   
			cout<<"\nID Roti : "; cin>>ptr->idRoti;
			cout<<"Nama Roti : "; cin>>ptr->namaRoti;
			cout<<"Harga Roti : "; cin>>ptr->hargaRoti;
			cout<<"Stok Roti : "; cin>>ptr->stokRoti;
			fprintf(baker,"%d %s %d %d\n", ptr->idRoti, ptr->namaRoti, ptr->hargaRoti, ptr->stokRoti);
			cout<<"\nData telah tersimpan\n";
		}
	  fclose(baker);
}

void bubbleAsc(){
    for(int k=0;k<jumlahRoti-1;k++){
        for(int j=0;j<jumlahRoti-1-k;j++){
            if(rt[j].hargaRoti > rt[j+1].hargaRoti){
                dataRoti temp = rt[j];
                rt[j] = rt[j+1];
                rt[j+1] = temp;
            }
        }
    }
}

void quickSort(int low, int high){
    int i = low;
    int j = high;
    int pivot = rt[(low+high)/2].hargaRoti;
    while(i<=j){
        while(rt[i].hargaRoti > pivot) i++;
        while(rt[j].hargaRoti < pivot) j--;

        if(i<=j){
            dataRoti temp = rt[i];
            rt[i] = rt[j];
            rt[j] = temp;
            i++;
            j--;
        }
    }
    if(low<j) quickSort(low,j);
    if(i<high) quickSort(i,high);
}

void lihatMenu(){
    int metode;
    bacaFile();
    cout<<"Jumlah data roti: "<<jumlahRoti<<endl;

    cout<<"\nPilih Metode Lihat\n";
    cout<<"1. Ascending \n";
    cout<<"2. Descending \n";
    cin.ignore();
    cout<<"Masukkan metode: ";
    cin>>metode;

    if(metode==1){
        bubbleAsc();
    }
    else if(metode==2){
        quickSort(0, jumlahRoti-1);
    }
    for(int i=0;i<jumlahRoti;i++){
        cout<<"\nID Roti   : "<<rt[i].idRoti<<endl;
        cout<<"Nama Roti : "<<rt[i].namaRoti<<endl;
        cout<<"Harga     : "<<rt[i].hargaRoti<<endl;
        cout<<"Stok      : "<<rt[i].stokRoti<<endl;
    }
}

void editMenu(){
    int idCari;
    int ketemu = 0;
    bacaFile();

    cout<<"\nMasukkan ID roti yang mau di edit: ";
    cin>>idCari;
    cout<<"Jumlah data roti: "<<jumlahRoti<<endl;

    for(int i=0;i<jumlahRoti;i++){
        if(rt[i].idRoti == idCari){
            ketemu = 1;
            cout<<"Data ditemukan!\n";
            cout<<"====================\n";
            cout<<"Data Lama\n";
            cout<<"====================\n";
            cout<<"Nama Roti  : "<<rt[i].namaRoti<<endl;
            cout<<"Harga Roti : "<<rt[i].hargaRoti<<endl;
            cout<<"Stok Roti  : "<<rt[i].stokRoti<<endl;
            cout<<"\n====================\n";
            cout<<"Data Baru\n";
            cout<<"====================\n";
            cout<<"Nama Roti : "; cin>>rt[i].namaRoti;
            cout<<"Harga Roti : "; cin>>rt[i].hargaRoti;
            cout<<"Stok Roti : "; cin>>rt[i].stokRoti;
            simpanFile();
            cout<<"\nData roti berhasil diperbarui\n";
            break;
        }
    }
    if(ketemu==0){
        cout<<"Data tidak ditemukan\n";
    }
}

int menuPembeli(){
	int pilmp;
	cout<<"=========================\n";
	cout<<"	WELCOME BUYER!\n";
	cout<<"=========================\n";
	cout<<"1. Cari roti\n2. Beli roti\n3. Invoice roti\n4. Logout\n";
	cout<<"Masukkan menu: "; cin>>pilmp;
	return pilmp;
}

void beliRoti(){
    int metode;
    int idCari;
    bacaFile();
    cout<<"Jumlah data roti: "<<jumlahRoti<<endl;

    cout<<"Pilih Metode Lihat:\n";
    cout<<"1. Ascending\n";
    cout<<"2. Descending\n";
    cout<<"Masukkan metode: ";
    cin>>metode;

    if(metode==1){
        bubbleAsc();
    }
    else if(metode==2){
        quickSort(0,jumlahRoti-1);
    }
    for(int i=0;i<jumlahRoti;i++){
        cout<<"\nID Roti : "<<rt[i].idRoti<<endl;
        cout<<"Nama Roti : "<<rt[i].namaRoti<<endl;
        cout<<"Harga Roti : "<<rt[i].hargaRoti<<endl;
        cout<<"Stok Roti : "<<rt[i].stokRoti<<endl;
    }
    cout<<"\nMasukkan ID roti yang ingin dibeli: ";
    cin>>idCari;
    for(int i=0;i<jumlahRoti;i++){
        if(rt[i].idRoti==idCari){
            cout<<"Masukkan jumlah beli: "; cin>>inv.jumlahBeli;
            strcpy(inv.namaRoti, rt[i].namaRoti);
            inv.hargaRoti = rt[i].hargaRoti;
            rt[i].stokRoti -= inv.jumlahBeli;
            simpanFile();
            cout<<"\nPembelian berhasil!\n";
            cout<<"Silakan pilih menu Invoice untuk mencetak struk\n";
        }
    }
}

void cariRoti(){

    int metode;
    char cari[50];
    int ketemu = 0;
    bacaFile();
    cout<<"Jumlah data roti: "<<jumlahRoti<<endl;

    cout<<"Pilih Metode Lihat:\n";
    cout<<"1. Sequential\n";
    cout<<"2. Binary\n";
    cout<<"Masukkan metode: ";
    cin>>metode;

    cout<<"\nMasukkan nama roti yang dicari: ";
    cin>>cari;

    // SEQUENTIAL SEARCH
    if(metode==1){
        for(int i=0;i<jumlahRoti;i++){
            if(strcmp(rt[i].namaRoti,cari)==0){
                cout<<"Roti ditemukan\n";
                cout<<"Nama  : "<<rt[i].namaRoti<<endl;
                cout<<"Harga : "<<rt[i].hargaRoti<<endl;
                cout<<"Stok  : "<<rt[i].stokRoti<<endl;
                ketemu=1;
                break;
            }
        }
    }
    // BINARY SEARCH
    else if(metode==2){
    // SORTING NAMA ROTI
    for(int i=0;i<jumlahRoti-1;i++){
        for(int j=i+1;j<jumlahRoti;j++){
            if(strcmp(rt[i].namaRoti,rt[j].namaRoti)>0){
                dataRoti temp = rt[i];
                rt[i] = rt[j];
                rt[j] = temp;
            }
        }
    }
    int low=0;
    int high=jumlahRoti-1;
    
    while(low<=high){
        int mid=(low+high)/2;
        int hasil = strcmp(rt[mid].namaRoti,cari);

        if(hasil==0){
            cout<<"Roti ditemukan\n";
            cout<<"Nama  : "<<rt[mid].namaRoti<<endl;
            cout<<"Harga : "<<rt[mid].hargaRoti<<endl;
            cout<<"Stok  : "<<rt[mid].stokRoti<<endl;
            ketemu=1;
            break;
        }
        else if(hasil<0){
            low=mid+1;
        }
        else{
            high=mid-1;
			}
		}
	}
		if(ketemu==0){
		cout<<"Roti tidak ditemukan\n";
	}
}

void invoiceRoti(){
    int total;
    total = inv.hargaRoti * inv.jumlahBeli;

    cout<<"\n========================\n";
    cout<<"     STRUK PEMBELIAN\n";
    cout<<"========================\n";
    cout<<"Nama Roti : "<<inv.namaRoti<<endl;
    cout<<"Harga     : "<<inv.hargaRoti<<endl;
    cout<<"Jumlah    : "<<inv.jumlahBeli<<endl;
    cout<<"Total     : "<<total<<endl;
    cout<<"========================\n";
}

void tampilanMK(){
	int pilih;
	char balik;
	do{
		system("cls");
		pilih = menuKyw();
		switch(pilih){
			case 1:
				tambahMenu();
				break;
			case 2:
				lihatMenu();
				break;
			case 3:
				editMenu();
				break;
			case 4:
				cout<<"Terima kasih baker! Selamat beristirahat\n";
				break;
			default:
				cout<<"Pilihan tidak valid\n";
	    }cout<<"\nKembali ke menu (y/t)? ";
        cin>>balik;
    }while(balik=='y' || balik=='Y');
}

void tampilanMP(){
	int pilih;
	char balik;
	do{
		system("cls");
		pilih = menuPembeli();
		switch(pilih){
			case 1:
				cariRoti();
				break;
			case 2:
				beliRoti();
				break;
			case 3:
				invoiceRoti();
				break;
			case 4:
				cout<<"Terima kasih telah berbelanja disini! Semoga harimu menyenangkan\n";
				break;
			default:
				cout<<"Pilihan tidak valid\n";
		}cout<<"\nKembali ke menu (y/t)? ";
        cin>>balik;
    }while(balik=='y' || balik=='Y');
}


int main()
{
	int pilih;
	do{
		system("cls");
		cout<<"\n=====================================\n";
		cout<<"      WELCOME TO WARM LOAF BAKERY\n";
		cout<<"=====================================\n";
		cout<<"1. Masuk sebagai Karyawan\n";
		cout<<"2. Masuk sebagai pembeli\n";
		cout<<"Masukkan pilihan: ";
		cin>>pilih;
		switch(pilih){
			case 1:
				if(Karyawan()){     
					tampilanMK();
				}
				break;
			case 2:
				tampilanMP();
				exit(0);
				break;
			default:
				cout<<"Pilihan tidak valid\n";
		}
	}while(true);
}


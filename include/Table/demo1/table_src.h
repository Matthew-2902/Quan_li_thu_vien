#pragma once
#include<cstdlib>
#include<iomanip>
//class table
//{
//	int hang,cot;
//	public:
//		table(int hang,int cot);
//		void tang_hang();
//		void tang_cot();
//		bool in();
//		void clr();
//};
table::table(int hang,int cot):hang(hang),cot(cot){}

void table::tang_hang(){hang++;}
void table::tang_cot(){cot++;}
void table::in(){
		int N=20;
		bool bienlogic=1;
		for(int socot=0;socot<cot;socot++)
			{
				for(int sohang=0;sohang<hang;sohang++)
				{
					if(bienlogic)
					{
						cout<<"|";
						bienlogic=0;
					}
					cout<<setw(N)<<"|";// can j them o day
				}
				cout<<"\n";
				bienlogic=1;
			}
		}
void table::clr(){system("cls");}

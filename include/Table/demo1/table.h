#pragma once
using namespace std;
// bang can so luong hang va cot

class table
{
	int hang,cot;
	public:
		table(int hang,int cot);
		void tang_hang();
		void tang_cot();
		void in();
		void clr();
};
#include"table_src.h"
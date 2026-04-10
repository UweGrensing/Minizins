/****************************************

		MINIZINS.C
		
		(c) 1994 by Uwe Grensing, Owingen, Germany
						
******************************************/


#include "minizins.h"
#include "resource.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

HINSTANCE hinst;
MINIZINSPARAM g_mz;


int PASCAL WinMain(HINSTANCE hinstCurrent,HINSTANCE hinstPrevious,LPSTR lpCmdLine,int nCmdShow)
{   
	FARPROC MyDlgFunc;

	hinst=hinstCurrent;
	
/* Init our structure */	
	memset(&g_mz,0,sizeof(g_mz));
	g_mz.TilgungsVerr=12;
	g_mz.ZinsVerr=12;
	g_mz.RpJ=12;
	
/* There we go... */	
	MyDlgFunc=MakeProcInstance((FARPROC) MainDlgProc,hinst);
	DialogBox(hinst,(LPCSTR)IDD_DIALOG,NULL,MyDlgFunc);
	FreeProcInstance(MyDlgFunc);
	
	return 0;
}


	
BOOL CALLBACK MainDlgProc(HWND hDlg,UINT message,WPARAM wParam,LPARAM lParam)
{
	switch(message)
	{
		case WM_INITDIALOG:
	    {
/* Have a seat in the middle of the screen */	    
		    RECT rc;
		    GetWindowRect(hDlg, &rc);
		    SetWindowPos(hDlg, NULL,((GetSystemMetrics(SM_CXSCREEN)-(rc.right-rc.left))/2),
		       ((GetSystemMetrics(SM_CYSCREEN)-(rc.bottom-rc.top))/2),0,0,SWP_NOSIZE|SWP_NOACTIVATE);
/* I don't want people writing novels in a data entry form */
		    SendDlgItemMessage(hDlg,IDC_BETRAG,EM_LIMITTEXT,15,0L);
		    SendDlgItemMessage(hDlg,IDC_ZINS,EM_LIMITTEXT,10,0L);
		    SendDlgItemMessage(hDlg,IDC_RATE,EM_LIMITTEXT,15,0L);
		    SendDlgItemMessage(hDlg,IDC_LAUFZEIT,EM_LIMITTEXT,15,0L);
		    SendDlgItemMessage(hDlg,IDC_RESTWERT,EM_LIMITTEXT,15,0L);
		    SendDlgItemMessage(hDlg,IDC_TILGUNGEN,EM_LIMITTEXT,5,0L);
		    SendDlgItemMessage(hDlg,IDC_ZINSVERR,EM_LIMITTEXT,5,0L);
		    SendDlgItemMessage(hDlg,IDC_RPJ,EM_LIMITTEXT,5,0L);
/* Write some zeroes in there */		    
		    SetValues(hDlg,&g_mz);
	    }
		return TRUE;
		case WM_COMMAND:
			switch (wParam)
			{
				case IDC_BERRATE:
					GetValues(hDlg,&g_mz);
					BerRatenhoehe(&g_mz);
					SetValues(hDlg,&g_mz);					
					GetValues(hDlg,&g_mz);
					BerRestwert(&g_mz);
					SetValues(hDlg,&g_mz);
					break;
				case IDC_BERZINS:
					GetValues(hDlg,&g_mz);
					BerZinssatz(&g_mz,NULL);
					SetValues(hDlg,&g_mz);
					break;
				case IDC_BERLAUFZEIT:
					GetValues(hDlg,&g_mz);
					BerLaufzeit(&g_mz);
					SetValues(hDlg,&g_mz);
					GetValues(hDlg,&g_mz);
					BerRestwert(&g_mz);
					SetValues(hDlg,&g_mz);					
					break;
				case IDC_BERRESTWERT:
					GetValues(hDlg,&g_mz);
					BerRestwert(&g_mz);
					SetValues(hDlg,&g_mz);
					break;
				case IDC_BERBETRAG:
					GetValues(hDlg,&g_mz);
					BerBetrag(&g_mz);
					SetValues(hDlg,&g_mz);
					GetValues(hDlg,&g_mz);
					BerRestwert(&g_mz);
					SetValues(hDlg,&g_mz);
					break;

				case IDC_ABOUT:
					MessageBox(hDlg,"(c) 1994-2006 by Grensing Business Technology Consulting GmbH.\nhttp://www.grensing.de\nDieses Programm darf beliebig weitergegeben werden.","MiniZins",MB_OK);
					break;
				
				case IDCANCEL:
				case IDOK:
/* This is the end, my friend, the end! */
					EndDialog(hDlg,TRUE);
					break;
			}
			return TRUE;
			
		break;
	}
	return FALSE;
}


int SetValues(HWND hDlg,LPMINIZINSPARAM pmz)
{
	char text[50];
	
	sprintf(text,"%.2f",pmz->Betrag);
/* We are in Germany, they want Commas (,), this should be done by setlocale!!! */
	*(strchr(text,'.'))=',';
	SetDlgItemText(hDlg,IDC_BETRAG,text);
	sprintf(text,"%.3f",pmz->Zinssatz*100.);
	*(strchr(text,'.'))=',';
	SetDlgItemText(hDlg,IDC_ZINS,text);
	sprintf(text,"%.2f",pmz->Ratenhoehe);
	*(strchr(text,'.'))=',';	
	SetDlgItemText(hDlg,IDC_RATE,text);
	sprintf(text,"%.0f",pmz->Laufzeit);
//	*(strchr(text,'.'))=',';	
	SetDlgItemText(hDlg,IDC_LAUFZEIT,text);
	sprintf(text,"%.2f",pmz->Restwert);
	*(strchr(text,'.'))=',';	
	SetDlgItemText(hDlg,IDC_RESTWERT,text);
	sprintf(text,"%u",pmz->TilgungsVerr);
	SetDlgItemText(hDlg,IDC_TILGUNGEN,text);
	sprintf(text,"%u",pmz->ZinsVerr);
	SetDlgItemText(hDlg,IDC_ZINSVERR,text);
	sprintf(text,"%u",pmz->RpJ);
	SetDlgItemText(hDlg,IDC_RPJ,text);
	sprintf(text,"%d",pmz->VgZ);
	SetDlgItemText(hDlg,IDC_VGZ,text);
	return TRUE;
}

int GetValues(HWND hDlg,LPMINIZINSPARAM pmz)
{
	char text[50];
	char *comma;
	
	GetDlgItemText(hDlg,IDC_BETRAG,text,sizeof(text));
/* And again our RTL should do this */	
	(comma=strchr(text,','))?(*comma='.'):1;
	pmz->Betrag=atof(text);
	GetDlgItemText(hDlg,IDC_ZINS,text,sizeof(text));
	(comma=strchr(text,','))?(*comma='.'):1;
	pmz->Zinssatz=atof(text)/100.;
	GetDlgItemText(hDlg,IDC_RATE,text,sizeof(text));
	(comma=strchr(text,','))?(*comma='.'):1;
	pmz->Ratenhoehe=atof(text);
	GetDlgItemText(hDlg,IDC_LAUFZEIT,text,sizeof(text));
	(comma=strchr(text,','))?(*comma='.'):1;
	pmz->Laufzeit=atof(text);
	GetDlgItemText(hDlg,IDC_RESTWERT,text,sizeof(text));
	(comma=strchr(text,','))?(*comma='.'):1;				
	pmz->Restwert=atof(text);
	GetDlgItemText(hDlg,IDC_TILGUNGEN,text,sizeof(text));
	pmz->TilgungsVerr=(unsigned)atoi(text);
	GetDlgItemText(hDlg,IDC_ZINSVERR,text,sizeof(text));
	pmz->ZinsVerr=(unsigned)atoi(text);
	GetDlgItemText(hDlg,IDC_RPJ,text,sizeof(text));
	pmz->RpJ=(unsigned)atoi(text);
	GetDlgItemText(hDlg,IDC_VGZ,text,sizeof(text));
	pmz->VgZ=(int)atoi(text);
 	return TRUE;
}


int BerRatenhoehe(LPMINIZINSPARAM pmz)
{
	double ew,lzj,tvj,rpj,zvj,rh,zins2;
	int zinskorrig;
/* Flag for zvj>tvj */
	zinskorrig=0;
/* I don't want casts inside a formula */
	tvj=(double)pmz->TilgungsVerr;
	zvj=(double)pmz->ZinsVerr;
	rpj=(double)pmz->RpJ;
	lzj=pmz->Laufzeit/12.;

	if (pmz->Laufzeit<12)
	{
		lzj=1;
		pmz->Zinssatz=pmz->Zinssatz*pmz->Laufzeit/12;
		pmz->Laufzeit=12;
	}
	
	if (zvj>tvj)
	{
		zinskorrig=1;
		zins2=pmz->Zinssatz;
		pmz->Zinssatz=(pow(1+(pmz->Zinssatz/zvj),zvj/tvj)-1)*tvj;
		zvj=tvj;
	}
	if (pmz->Zinssatz>0)
	{	

		ew=pow(1+pmz->Zinssatz/zvj,lzj*zvj);
		rh=(pmz->Restwert-(ew*pmz->Betrag))/(((1.-ew)/(pmz->Zinssatz/zvj))*((tvj/zvj-1.)*(pmz->Zinssatz/zvj)/2.+tvj/zvj+tvj*pmz->VgZ*pmz->Zinssatz/360));
		pmz->Ratenhoehe=rh*tvj/rpj;
	}
	else
		pmz->Ratenhoehe=(pmz->Betrag/pmz->Laufzeit)*(12./rpj);
	if (zinskorrig)
		pmz->Zinssatz=zins2;
	return TRUE;
}

int BerZinssatz(LPMINIZINSPARAM pmz,LPEFFZINSPARAM pezp)
{
	double i1,zv,tv,tk,lz,ew,d;

	zv=(double)pmz->ZinsVerr;
	tv=(double)pmz->TilgungsVerr;
	tk=pmz->Ratenhoehe*((double)pmz->RpJ/tv);
	lz=pmz->Laufzeit/12.;
	
	do
	{
		ew=pow(1+pmz->Zinssatz/zv,lz*zv);
//I1 = (T2 * (1 - EW) * ((TV * I - ZV * I + 2 * TV * ZV) / (2 * ZV) + ((ZV * TV * v * I) / 360))) / (S - (EW * B0))		
		i1=(tk*(1.-ew)*((tv*pmz->Zinssatz-zv*pmz->Zinssatz+2.*tv*zv)/(2*zv)+((zv*tv*pmz->VgZ*pmz->Zinssatz)/360)))/(pmz->Restwert-(ew*pmz->Betrag));
		d=fabs(i1-pmz->Zinssatz);
		pmz->Zinssatz=i1;
	} while (d>0.000000001);
	return TRUE;
}


int BerLaufzeit(LPMINIZINSPARAM pmz)
{
	double zv, tv, y, tk, lz, zins2;
	int zinskorrig;
	
	zv=(double)pmz->ZinsVerr;
	tv=(double)pmz->TilgungsVerr;
	tk=pmz->Ratenhoehe*((double)pmz->RpJ/tv);

	zinskorrig=0;
	if (zv>tv)
	{
		zinskorrig=1;                                            
		zins2=pmz->Zinssatz;
		pmz->Zinssatz=(pow(1+(pmz->Zinssatz/zv),zv/tv)-1)*tv;
		zv=tv;
	}
	y=tk*(((tv/zv-1.)*pmz->Zinssatz)/(zv*2.)+tv/zv+tv*pmz->VgZ*pmz->Zinssatz/360);
	lz=log((pmz->Restwert*(pmz->Zinssatz/zv)-y)/((pmz->Zinssatz*pmz->Betrag)/zv-y))/(zv*log(1.+pmz->Zinssatz/zv));
	pmz->Laufzeit=lz*12.;
	if (zinskorrig)
		pmz->Zinssatz=zins2;
		
	return TRUE;
}
	
	
	
int BerRestwert(LPMINIZINSPARAM pmz)
{
			
	double zv, tv, ew, lz, rpj, tk;

	zv=(double)pmz->ZinsVerr;
	tv=(double)pmz->TilgungsVerr;
	rpj=(double)pmz->RpJ;
	lz=pmz->Laufzeit/12.;
	tk=pmz->Ratenhoehe*(rpj/tv);
	
	if (pmz->Laufzeit<12)
	{
		lz=1;
		pmz->Zinssatz=pmz->Zinssatz*pmz->Laufzeit/12;
		pmz->Laufzeit=12;
	}
	
	ew=pow(1+pmz->Zinssatz/zv,lz*zv);
	
	pmz->Restwert=tk*(1.-ew)*zv/pmz->Zinssatz*((tv/zv-1.)*pmz->Zinssatz/(zv*2)+tv/zv+tv*pmz->VgZ*pmz->Zinssatz/360)+ew*pmz->Betrag;
	
	return TRUE;
}


int BerBetrag(LPMINIZINSPARAM pmz)
{
			
	double zv, tv, ew, lz, rpj, tk;

	zv=(double)pmz->ZinsVerr;
	tv=(double)pmz->TilgungsVerr;
	rpj=(double)pmz->RpJ;
	lz=pmz->Laufzeit/12.;
	tk=pmz->Ratenhoehe*(rpj/tv);		
	ew=pow(1+pmz->Zinssatz/zv,lz*zv);
	pmz->Betrag=(pmz->Restwert-tk*(1.-ew)*zv/pmz->Zinssatz*((tv/zv-1.)*pmz->Zinssatz/(zv*2)+tv/zv+tv*pmz->VgZ*pmz->Zinssatz/360))/ew;
	return TRUE;
}				

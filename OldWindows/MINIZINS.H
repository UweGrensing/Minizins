
#include <windows.h>


typedef struct
{
	double		Betrag;
	double		Zinssatz;
	double		Ratenhoehe;
	double	 	Laufzeit;
	double		Restwert;
	unsigned	TilgungsVerr;
	unsigned	ZinsVerr;
	unsigned	RpJ;
	int			VgZ;
}	MINIZINSPARAM;

typedef struct
{
	int		ZahlungsOffset;
	enum	BerArt { Nominal,PAngV,IntlZins,USZins } Berechnung;
}	EFFZINSPARAM;


typedef MINIZINSPARAM *		LPMINIZINSPARAM;
typedef EFFZINSPARAM *		LPEFFZINSPARAM;


BOOL CALLBACK MainDlgProc(HWND,UINT,WPARAM,LPARAM);

int	BerBetrag(LPMINIZINSPARAM);
int	BerZinssatz(LPMINIZINSPARAM,LPEFFZINSPARAM);
int BerLaufzeit(LPMINIZINSPARAM);
int BerRestwert(LPMINIZINSPARAM);
int BerRatenhoehe(LPMINIZINSPARAM);
	                         
int GetValues(HWND,LPMINIZINSPARAM);
int SetValues(HWND,LPMINIZINSPARAM);
	                         
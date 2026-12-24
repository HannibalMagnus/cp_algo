Objasnienie paczki:
	- chk.cpp program do sprawdzenia poprawnosci wyjscia (bez weryfikacji 1-szej linii). Aby z niej skorzystac nalezy do nie wkleic test oraz wynik naszego programu odzielone nowa linia ("\n"). Program wypisze "C" gdy wyjscie jest poprawne lub "I [...]", gdy jest niepoprwne. W razie komunikatu o bledzie program wypisze (mniej wiecej) jaki to blad.
	- gen.cpp program do generowania testow - robi to losowo z rowna szansa dla kazdego stosu ze to wlasnie na nim znajdzie sie i-ty klocek. Aby zmienic wielkosci generowanych testow nalezy zmienic przypisane do m i n wartosci. Seed to Process ID.
	- spr.sh zawiera kod, ktory uruchamia sprawdzanie (jest on wolny i jednowatkowy). Aby z niego skorzystac nalezy posiadac swoj kod nazwany han.cpp w tym folderze co ten plik oraz 2 wyzej wymienione, a nastepnie w terminalu wpisac "chmod +x spr.sh" i uruchomic program "./spr.sh". Ostani sprawdzony test pojawi sie w folderze bin (wszczegolnosci jesli okaze sie ze wynik naszego programu byl bledny spradzarka zakonczy dzialanie, a owy test bedzie w katalogu "./bin")
	- Testy - paczka zawiera wygenerowane losowo testy przy pomocy programu gen.cpp. W plikach out znajduje sie tylko pierwszy wiersz. (Istnieje ryzyko ze moja wzorcowka nie jest poprawna) 
		1) 1000 malych testow n, m <= 20 ("./in1" oraz "./out1", pliki to "hani.in" oraz "hani.out" 1 <= i <= 1000)
		2) 100 max testow n = m = 1000000 ("./in2" oraz "./out2", pliki to "mi.in" oraz "mi.out" 1 <= i <= 100)
	
Autor: Piotr Guzinski, 3 LO Gdynia
V 1.10 15.10.2025

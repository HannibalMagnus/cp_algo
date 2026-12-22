#include <iostream>
#include <ctime>

using namespace std;

int main()
{
    int w = 24;
    
    time_t ttime = time(0);
    tm *local_time = localtime(&ttime);
    int m = 1 + local_time->tm_mon;
    
    if(m!=12){
        cout<<"Eee... Dzisiaj nie jest Grudzień, no ale dobra, udawajmy że dziś jest grudzień.\n";
    }
                 
    int n = local_time->tm_mday;
    
    cout<<"Dzisiaj jest "<<n<<" grudnia.\n";
    if(w-n<5){
        if(n==w){
            cout<<"Wigilia jest już dzisiaj! Hurra! Hurra! Hurraaaaa!!!!\n";
        }else if(n==w-1){
            cout<<"Do wigilii został już tylko 1 dzień!!\n\n";
        }else{
            cout<<"Do wigilii zostały już tylko "<<24-n<<" dni!\n\n";
        }
    }else{
        cout<<"Do wigilii zostało "<<24-n<<" dni.\n\n";
    }
    
    switch(n){
        case 1:
            cout<<"Zielenią mieni się, a w lesie bez bąbek jest.\nGdy już znajdziesz, wciśnij enter.\n";
            cin.get();
            cout<<"To choinka! Ania dostaje bułkę (na dobry początek) i liliową kokardkę, a Mila dostaje różową kokardkę i kryształ różowości.";
            break;
        case 2:
            cout<<"Cztery kopyta ma, lecz nie ihaha.\nGdy już znajdziesz, wciśnij enter.";
            cin.get();
            cout<<"To renifer! Ania dostaje ciemną kulkę i 7 małych, a Mila dostaje jasną kulkę i 7 małych.\n";
            break;
        case 3:
            cout<<"Każdy inna i niepowtarzalny, ale raczej teraz z nieba nie spadną.\nGdy już znajdziesz, wciśnij enter.\n";
            cin.get();
            cout<<"To płatek śniegu! Ania dostaje fioletowo-tęczową bransoletkę, a Mila dostaje różowo-niebieską bransoletkę.";
            break;
        case 4:
            cout<<"Choinkę ozdabia, na gałązkach wisi.\nGdy już znajdziesz, wciśnij enter.\n";
            cin.get();
            cout<<"To bombka! Ania dostaje zozola colowego, a Mila dostaje zozola multiwitaminę (bez nieprzyjemnego musu).";
            break;
        case 5:
            cout<<"Prezenty chowa tam mikołaj, więc to coś ma sporo łat.\nGdy już znajdziesz, wciśnij enter.\n";
            cin.get();
            cout<<"To worek! Ania i Mila dostają po równo.";
            break;
        case 6:
            cout<<"Ma czerwono-biały strój, z czarnymi wsatwkami.\nGdy już znajdziesz, wciśnij enter.\n";
            cin.get();
            cout<<"To św. Mikołaj! Ania dostaje ogień i baby-8, a Mila dostaje ogień i prezent.";
            break;
        case 7:
            cout<<"Choinkę zdobi do kokoła i ciągle świeci na biało lub kolorowo.\nGdy już znajdziesz, wciśnij enter.\n";
            cin.get();
            cout<<"To światełka! Ania dostaje czarnonogą pandę, a Mila dostaje białonogą pandę.";
            break;
        case 8:
            cout<<"Nie tylko na święta, na urodziny dostajesz to też.\nGdy już znajdziesz, wciśnij enter.\n";
            cin.get();
            cout<<"To prezent! Piłka jest wspólna.";
            break;
        case 9:
            cout<<"Mikołaj siedzi w nich, gdy ciągną je renifery.\nGdy już znajdziesz, wciśnij enter.\n";
            cin.get();
            cout<<"To sanie! Ania dostaje 50gr i 20gr, a Mila dostaje 3x20gr i 10gr.";
            break;
        case 10:
            cout<<"Jezusek tam śpi.\nGdy już znajdziesz, wciśnij enter.\n";
            cin.get();
            cout<<"To kołyska! Ania dostaje fresh fruity, a Mila dostaje kasztanka.";
            break;
        case 11:
            cout<<"Dzyń, dzyń, dzyń...\nGdy już znajdziesz, wciśnij enter.\n";
            cin.get();
            cout<<"To dzwonki! Ania dostaje matowego kauczuka, a Mila dostaje półprzeźroczytego kauczuka.";
            break;
        case 12:
            cout<<"Szóstego grudnia tam prezenty, ale też stopę ogrzewasz nią.\nGdy już znajdziesz, wciśnij enter.\n";
            cin.get();
            cout<<"To skarpetka! Ania dostaje czekoladę z x, a Mila dostaje czekoladę z -. W razie problemów decyduje i dzieli mama.";
            break;
        case 13:
            cout<<"Na świątecznym stole wita, ale w morzu przedtem pływa.\nGdy już znajdziesz, wciśnij enter.\n";
            cin.get();
            cout<<"To ryba! Ania dostje niebieski, a Mila dostaje różowy.";
            break;
        case 14:
            cout<<"Świąteczne ciasteczka o są, polukruj je i na choinkę chops!\nGdy już znajdziesz, wciśnij enter.\n";
            cin.get();
            cout<<"To pierniczki! Ania dostaje niebieskooką świnię i niebieskiego, a Mila dostaje różowooką świnię i niebieskiego.";
            break;
        case 15:
            cout<<"Dziadek czasem podpiera się nią, ale na słodko też zjadasz ją.\nGdy już znajdziesz, wciśnij enter\n";
            cin.get();
            cout<<"To laska! Ania dostaje pomarańczowo zieloną kulkę, a Mila dostaje niebieską kulkę.";
            break;
        case 16:
            cout<<"Składa się z 2 lub 3 kul śniegu.\nGdy już znajdziesz, wciśnij enter.\n";
            cin.get();
            cout<<"To bałwan! Ania dostaje \"garniturka\", a Mila dostaje minoinka z fryzurką. Pokraczny smok jest wspólny.";
            break;
        case 17:
            cout<<"Gdy siadasz do kolacji, jest jako pierwsza na niebie.\nGdy już znajdziesz, wciśnij enter.\n";
            cin.get();
            cout<<"To gwiazdka! Ania dostaje naciętą, a Mila dostaje nie naciętą.";
            break;
        case 18:
            cout<<"Skrzydła aureola i często biały strój.\nGdy już znajdziesz, wciśnij enter.\n";
            cin.get();
            cout<<"To anioł! Ania dostaje i Mila dostają po równo.";
            break;
        case 19:
            cout<<"Tylko potrząśnij, a śnieg tam zacznie padać.\nGdy już znajdziesz, wciśnij enter.\n";
            cin.get();
            cout<<"To kula śniegowa(z wodą i białymi paproszkami w śordku)! Prezent jest wspólny.";
            break;
        case 20:
            cout<<"Spiczaste uszy mają i Mikołaja wspierają.\nGdy już znajdziesz, wciśnij enter.\n";
            cin.get();
            cout<<"To elfy! Ania dostaje fioletowy, a Mila dostaje różowy.";
            break;
        case 21:
            cout<<"w wosku sznureczek, zapałką podpal go i mamy ________.\nGdy już znajdziesz, wciśnij enter.\n";
            cin.get();
            cout<<"To świeczka! Ania dostaje czerwony, a Mila dostaje pomarańczowy";
            break;
        case 22:
            cout<<"Na choince może wisieć, lecz w urodziny dajesz je klasie.\nGdy już znajdziesz, wciśnij enter.\n";
            cin.get();
            cout<<"To cukierek! Ania dostaje myszkota, a Mila dostaje dinozura.";
            break;
        case 23:
            cout<<"Do skarpetki chowasz go, a 6 grudnia już go nie ma.\nGdy już znajdziesz, wciśnij enter.\n";
            cin.get();
            cout<<"To list do Mikołaja! Wpiszcie link, a zobaczycie :)";
            break;
        case 24:
            cout<<"Dzielisz się nim przy rodzinnym stole mówiąc życzenia.\nGdy już znajdziesz, wciśnij enter.\n";
            cin.get();
            cout<<"To opłatek! Ania dostaje naklejki, które są luzem, a Mila dostaje te w woreczku.";
    }

    return 0;
}

# CLIParser

Projekt vytvořený v rámci NPRG043 Richardom Prčekom a Markem Pučejdlem.

Knihovna sloužící k parsování command line, C++.

## Základní popis
Knihovna skrze objekt knihovní třídy **CLIParser** umožnuje nastavit *options* příkazové řádky, specifikovat jejich požadavky jako například počet argumentů a jejich datový typ, či zda je daný option povinný/volitelný, případně jaké může mít aliasy. Při tvorbě options pak uživatel dostává klíče (pointery), kterými se posléze dotazuje.

Poté uživatel nakonfigurovanému objektu předá skutečné runtime argumenty příkazové řádky. Knihovna mu umožní je validovat a poskytne mu objekt **CLIRequester**, který zpřístupní konkrétní načtené hodnoty jednotlivých options pomocí klíčů obdržených při tvorbě options.

## Návod k základnímu použití
### Nastavení v rámci *CLIParseru*
Po instanciaci *CLIParseru* lze přidat option metodou
`auto&& option_key = parser.add_option<typ optionu>(jméno).build();`

Tečkovou notací pak lze optionu přidat chtěné vlastnosti, například:  
`.add_option<int>("--repetitions").set_argc(1).set_min_value(1).set_max_value(10).mandatory().build();`  
kde vzniklý **povinný** option **--repetitions** přijímá **jeden** argument typu **integer** s **minimální hodnotou 1** a **maximální hodnotou 10**.
Tyto podmínky by pak byly kontrolovány při validaci command line.

Obdobně je zadávána i *help message* náležející k danému optionu:  
`auto&& flag_key = parser.add_flag("-r").set_help_message("Deletes folder recursively (containing their inputs)").build();`  
K vyvolání všech help messages pak slouží metoda `.get_help()`

Pro nastavení aliasu pak:  
`auto&& flag_key = parser.add_flag("-r").add_alias("--recursive").build();`

Různé optiony se stejným jménem se nepřipouští, stejně jako option s prázdným jménem.

Plain argumenty se nastavují obdobně jako options, ale připouští se **pouze typu string**.
Lze u nich nastavit *help zpráva* zda jsou *mandatory* a jaká je jejich *defaultní hodnota*.
`auto&& time = parser.add_positional_argument("time")  
        .set_help_message("time is what clock measures")
        .mandatory()
        .build();`


### Extrakce hodnot z *CLIRequesteru*
Konkrétní CLIRequester je získán z CLIParseru po vložení argumentů příkazové řádky:  
`CLIRequester req = parser.parse(args);`  

Konkrétní argumenty optionu jsou pak vydány *buďto* jako *std::vector hodnot příslušného typu*:  
`vector<int> ports = req.get_option_values<int>(ports);`  
*nebo* jako jednotlivý argument:
`auto&& port_val = req.get_option_value(ports);`
(technicky vrací první prvek vektoru který by vracel `.get_option_values`)

Hodnoty plain argumentů získáte takto:
`string& = req.get_positional_arg(command);`

## Jednoduchý příklad
```
#include <iostream>
#include <vector>
#include "cli_parser.hpp"
#include "cli_requester.hpp"

int main(int argc, char* argv[]) {
    // Převod C-style argumentů na vektor stringů
    std::vector<std::string> args(argv + 1, argv + argc);
    
    CLIParser parser;

    // Registrace jednoduchého flagu
    auto&& verbose = parser.add_flag("--verbose").build();

    // Parsování argumentů
    CLIRequester req = parser.parse(args);

    // Kontrola, zda byl flag zadán uživatelem
    if (req.is_flag_set(verbose)) {
        std::cout << "Verbose mod je aktivni.\n";
    }

    return 0;
}
```

## Pokročilejší příklad
```
#include <iostream>
#include <vector>
#include "cli_parser.hpp"
#include "cli_requester.hpp"

int main(int argc, char* argv[]) {
    std::vector<std::string> args(argv + 1, argv + argc);
    CLIParser parser;

    // Přidání povinného celočíselného option s min/max omezením
    auto&& port = parser.add_option<int>("--port")
          .set_min_value(1024)
          .set_max_value(65535)
          .add_alias("-p")
          .mandatory();
          .build();

    // Přidání textového option s omezením na konkrétní hodnoty
    auto&& mode = parser.add_option<std::string>("--mode")
          .set_enum_values({"release", "debug"})
          .build();


    // Parsování argumentů
    CLIRequester req = parser.parse(args);

    // Získání naparsovaných celočíselných hodnot
    int port_val = req.get_option_values(port);
    
    std::cout << "Startuji server na portu: " << ports[0] << "\n";

    return 0;
}
```

## Sestavení a integrace
### Sestavení projektu
Pro rychlé sestavení knihovny a ukázkového programu (`example-program`) využijte připravené skripty, které automaticky zkonfigurují a sestaví projekt pomocí CMake presetů do složky `build`:

* **Linux:** Spusťte `./install.sh`
* **Windows:** Spusťte `install.bat`

### Použití ve vlastním projektu
Knihovna je navržena tak, aby šla snadno integrovat do jiných CMake projektů.

1. Zkopírujte složku `argument-parser` do adresáře vašeho projektu.
2. Ve vašem hlavním `CMakeLists.txt` přidejte tuto složku a nalinkujte knihovnu k vašemu programu:

`add_subdirectory(#zde cesta k argument-parser složce)`
`target_link_libraries(my_app PRIVATE argument-parser)`

## Generování dokumentace
Projekt obsahuje Doxygen konfigurační soubor pro generování API dokumentace

1. Ujistěte se, že máte nainstalovaný `doxygen`.
2. Z kořenového adresáře projektu spusťte příkaz: `doxygen docs/Doxyfile`
3. Vygenerovaná dokumentace se uloží do složky `html/`. Pro její zobrazení otevřete soubor `html/index.html` ve svém webovém prohlížeči.
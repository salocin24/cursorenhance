
#include <iostream>
#include <windows.h>
#include <string>
#include "CursorSearch.h"
#include <filesystem>

namespace fs = std::filesystem;

// todo:
// add more options to replace
// try to figure out a way to automatically guess what should be replaced where


int main()
{
	// MAKE SURE SLASHES ARE CORRECT IN THE PATH!!!!!!
	std::cout << R"(
       ,
       \`-._           __
        \\  `-..____,.'  `.
         :`.         /    \`.
         :  )       :      : \
          ;'        '   ;  |  :
          )..      .. .:.`.;  :
         /::...  .:::...   ` ;
         ; _ '    __        /:\
         `:o>   /\o_>      ;:. `.
        `-`.__ ;   __..--- /:.   \
        === \_/   ;=====_.':.     ;
         ,/'`--'...`--....        ;
              ;                    ;
            .'                      ;
          .'                        ;
        .'     ..     ,      .       ;
       :       ::..  /      ;::.     |
      /      `.;::.  |       ;:..    ;
     :         |:.   :       ;:.    ;
     :         ::     ;:..   |.    ;
      :       :;      :::....|     |
      /\     ,/ \      ;:::::;     ;
    .:. \:..|    :     ; '.--|     ;
   ::.  :''  `-.,,;     ;'   ;     ;
.-'. _.'\      / `;      \,__:      \
`---'    `----'   ;      /    \,.,,,/
                   `----`              

)" << '\n';
    while (true) {

        std::cout << "\nEnter path for new cursor folder: ";
        std::string pathToNewCursors;
        std::getline(std::cin, pathToNewCursors);

        pathToNewCursors += '/';
        //std::string pathToNewCursors = "C:/Users/colco/Downloads/breeze-light/";
        if (pathToNewCursors[2] == '/')
        {
            std::replace(pathToNewCursors.begin(), pathToNewCursors.end(), '/', '\\');
        }


        int cursorOption = 99;
        try
        {
            menu(pathToNewCursors, cursorOption);
            break;
        }

        catch (fs::filesystem_error& err)
        {
            std::cerr << "Error accessing folder: " << err.what() << std::endl;
        }
    
    }
	
}

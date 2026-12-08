//
// Programme 2 : test de création de thread
//

define SYSC_EXIT        100
define SYSC_PUTI        200
define SYSC_NEW_THREAD  300
define SYSC_SLEEP       400
define SYSC_GETCHAR     500

    // *** création du thread fils ***
    sysc SYSC_NEW_THREAD       // crée un fils
    ifgt pere                  // si AC > 0, on est le père

    // *** code du fils ***
    set 1000                   // AC = 1000
    sysc SYSC_PUTI             // afficher AC
    sysc SYSC_EXIT             // fin du fils

pere:
    // *** code du père ***
    set 2000                   // AC = 2000
    sysc SYSC_PUTI             // afficher AC
    sysc SYSC_EXIT             // fin du père

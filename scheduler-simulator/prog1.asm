define SYSC_EXIT        100
define SYSC_PUTI        200
define SYSC_NEW_THREAD  300
define SYSC_SLEEP       400
define SYSC_GETCHAR     500

set 3000

loop:
    iflt after_loop
    sub incr
    sysc SYSC_PUTI
    jump loop

after_loop:
    // Lire un caractère
    sysc SYSC_GETCHAR
    sysc SYSC_PUTI

    // Attendre 4 secondes
    set 4
    sysc SYSC_SLEEP

    // Afficher encore AC
    sysc SYSC_PUTI

    sysc SYSC_EXIT

incr: data 200

/*
** EPITECH PROJECT, 2026
** const_values.c
** File description:
** myftp
*/

const char FTP_DEFAULT_LOGIN[] = "Anonymous";
const char FTP_DEFAULT_PASSWORD[] = "";

const char FTP_150_OPENING_CONNECTION[] =
    "150 File status okay; opening data connection.\r\n";
const char FTP_200_RESPONSE[] = "200 %s okay.\r\n";
const char FTP_214_HELP[] = "214 Help\r\n";
const char FTP_220_SERVICE_READY[] = "220 Service ready for new user.\r\n";
const char FTP_221_SERVICE_CLOSING[] =
    "221 Service closing control connection.\r\n";
const char FTP_226_CLOSING_CONNECTION[] = "226 Closing data connection.\r\n";
const char FTP_227_PASSIVE_MODE[] =
    "227 Entering Passive Mode (%d,%d,%d,%d,%d,%d).\r\n";
const char FTP_230_USER_LOGGED[] = "230 User logged in, proceed.\r\n";
const char FTP_250_ACTION_SUCCESS[] =
    "250 Requested file action okay, completed.\r\n";
const char FTP_257_PATHNAME[] = "257 \"%s\"\r\n";
const char FTP_331_NEED_PASSWORD[] = "331 User name okay, need password.\r\n";
const char FTP_425_NO_DATA_CONNECTION[] = "425 Can't open data connection.\r\n";
const char FTP_500_BAD_COMMAND[] =
    "500 Syntax error, command unrecognized.\r\n";
const char FTP_501_SYNTAX_ERROR[] =
    "501 Syntax error in parameters or arguments.\r\n";
const char FTP_503_BAD_SEQUENCE[] = "503 Bad sequence of commands.\r\n";
const char FTP_530_NOT_LOGGED[] = "530 Not logged in.\r\n";
const char FTP_550_ACTION_ERROR[] = "550 Requested action not taken.\r\n";

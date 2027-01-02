#include <Core/Termino.h>

termino64_t pack_termino(termino_t termino) {
    uint64_t text = termino.text;
    uint64_t foreground = pack_color(termino.foreground);
    uint64_t background = pack_color(termino.background);
    return text | (foreground << 8) | (background << 32) | (text << 56);
}
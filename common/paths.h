#ifndef PATHS_H
#define PATHS_H

#include <string>

// Compilado normal, los archivos se buscan relativos al directorio actual. El instalador compila
// con STARDEW_DATA_DIR y STARDEW_CONFIG_DIR apuntando a ~/.local/share/NAME/<programa>/ y a
// ~/.config/NAME/, asi los binarios se pueden ejecutar desde cualquier lado.
#ifndef STARDEW_DATA_DIR
#define STARDEW_DATA_DIR ""
#endif

#ifndef STARDEW_CONFIG_DIR
#define STARDEW_CONFIG_DIR ""
#endif

namespace paths {

inline std::string data(const std::string& relative) { return STARDEW_DATA_DIR + relative; }

inline std::string config(const std::string& relative) { return STARDEW_CONFIG_DIR + relative; }

}  // namespace paths

#endif

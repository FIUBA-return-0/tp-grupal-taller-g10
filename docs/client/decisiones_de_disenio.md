# Decisiones de diseño

## Para Map view

Se necesitaba usar **SDL_RenderCopyF** porque si hay zoom decimal, el renderer puede aprovechar esos floats para dibujar mejor y no dejar costuras o que se mueva mal el mapa cuando el player se mueve interpolado.
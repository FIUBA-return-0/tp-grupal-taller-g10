#ifndef MESSAGES_H
#define MESSAGES_H


// --- conexion ---
inline constexpr char WRONG_ARGUMENTS[] = "Too few arguments\n";
inline constexpr char UNEXPECTED_ERROR[] = "Unexpected error\n";
inline constexpr char ACCEPTOR_SHUTDOWN[] = "Acceptor shutdown\n";
inline constexpr char SHUTDOWN_ERROR[] = "The socket has already shutdown";
inline constexpr char CLOSING_CLIENT_ERROR[] = "The client has already closed the socket\n";
inline constexpr char CLOSING_SOCKET_ERROR[] = "The socket is already closed";
inline constexpr char ACCEPTOR_ERROR_PREFIX[] = "Acceptor: ";
inline constexpr char CLIENT_HANDLER_ERROR_PREFIX[] = "ClientHandler: ";
inline constexpr char CANNOT_FULFILL_REQUEST[] = "cannot fulfill request";
inline constexpr char CANNOT_FULFILL_REQUEST_FOR[] = "cannot fulfill request for ";
inline constexpr char REQUEST_PROCESSING_ERROR[] = "Error procesando request: ";

// --- lobby y partidas ---
inline constexpr char PARTY_CREATED[] = "Successfully created!";
inline constexpr char PARTY_JOINED[] = "Successfully joined!";
inline constexpr char PARTY_LEFT[] = "Successfully left the party!";
inline constexpr char PARTY_NOT_FOUND[] = "party not found";
inline constexpr char PARTY_FULL[] = "the party is full";
inline constexpr char PARTY_NOT_REGISTERED[] = "party not registered: ";
inline constexpr char COULD_NOT_CREATE_PARTY[] = "could not create the party";
inline constexpr char ALREADY_JOINED_PARTY[] = "you already joined this party";
inline constexpr char JOINED[] = "joined";
inline constexpr char CUSTOMIZE_YOUR_CHARACTER[] = "customize character";
inline constexpr char JOIN_PARTY_FIRST[] = "join the party first";
inline constexpr char NOT_IN_PARTY[] = "you are not in a party.";
inline constexpr char NOTHING_TO_SELL[] = "nothing to sell here";
inline constexpr char NOTHING_TO_USE[] = "nothing to use here";
inline constexpr char PLAYER_NOT_FOUND[] = "player not found";
inline constexpr char NOT_CONNECTED[] = " is not connected";

// --- archivos y mapas ---
inline constexpr char COULD_NOT_OPEN_FILE[] = "could not open file: ";
inline constexpr char COULD_NOT_WRITE[] = "could not write ";
inline constexpr char CORRUPT_FILE[] = "corrupt ";
inline constexpr char UNKNOWN_MAP[] = "Unknown map: ";
inline constexpr char WORLD_NOT_OBJECT[] = "World must be an object containing named maps";
inline constexpr char SCENARIO_ERROR_PREFIX[] = "Scenario '";
inline constexpr char INVALID_MAP_DIMENSIONS[] =
        "map dimensions must be integers between 1 and 255";
inline constexpr char TERRAIN_HEIGHT_MISMATCH[] = "terrain height does not match map height";
inline constexpr char TERRAIN_WIDTH_MISMATCH[] = "terrain row width does not match map width";
inline constexpr char INVALID_TILE[] = "not a valid tile/terrain: ";
inline constexpr char OBJECTS_NOT_ARRAY[] = "objects must be an array";
inline constexpr char INVALID_OBJECT[] = "not a valid object: ";
inline constexpr char INVALID_OBJECT_COORDINATES[] =
        "object coordinates must be integers inside the map: ";
inline constexpr char OBJECT_FOOTPRINT_OUTSIDE_MAP[] = "object footprint extends outside the map: ";
inline constexpr char MAP_HEIGHT_MISMATCH[] = "Map height does not match terrain";
inline constexpr char MAP_WIDTH_MISMATCH[] = "Map width does not match terrain";
inline constexpr char OBJECT_OUTSIDE_MAP[] = "Object outside map: ";
inline constexpr char TILE_OUTSIDE_MAP[] = "Tile position outside map";
inline constexpr char CANNOT_RESTORE_FERTILIZED[] = "Cannot restore fertilized tile at (";
inline constexpr char DUPLICATE_PORTAL[] = "Duplicate portal cell in ";
inline constexpr char NO_FREE_NPC_CELL[] = "No free cell for the NPC in ";
inline constexpr char NO_WALKABLE_ARRIVAL[] = "No walkable arrival next to portal in ";
inline constexpr char MISSING_BUILDING_EXIT[] = "Missing exit in ";
inline constexpr char MISSING_PORTAL_ARRIVAL[] = "Missing arrival marker for portal from ";
inline constexpr char PORTAL_DESTINATION_SEPARATOR[] = " to ";
inline constexpr char DUPLICATE_HOUSE[] = "Duplicate house in ";
inline constexpr char HOUSE_NAME_SEPARATOR[] = ": ";
inline constexpr char MAP_NOT_FOUND[] = "Map not found: ";
inline constexpr char NO_PLAYER_SPAWN[] = "No player spawn was found";
inline constexpr char DROP_DISCARDED_PREFIX[] = "Drop descartado: el mapa '";
inline constexpr char DROP_MAP_NOT_FOUND[] = "' no existe";
inline constexpr char DECORATION_DISCARDED_TYPE[] = "Mueble descartado: tipo ";
inline constexpr char DECORATION_WITHOUT_CONFIG[] = " sin config";
inline constexpr char DECORATION_DISCARDED_AT[] = "Mueble descartado en (";

// --- config.toml ---
inline constexpr char TOML_MISSING[] = "Falta '";
inline constexpr char TOML_INVALID_TYPE_IN[] = "' o tiene un tipo inválido en ";
inline constexpr char TOML_OUT_OF_RANGE_IN[] = "' fuera de rango en ";
inline constexpr char TOML_IN_TABLE[] = "' en '";
inline constexpr char TOML_NOT_ARRAY_IN[] = "' o no es un array en ";
inline constexpr char TOML_INVALID_ELEMENT[] = "' contiene un elemento de tipo inválido";
inline constexpr char TOML_NOT_TABLE_IN[] = "' o no es una tabla en ";
inline constexpr char TOML_INVALID_TYPE[] = "' tiene un tipo inválido";
inline constexpr char TOML_INVALID_VALUE[] = " inválido en config.toml: '";
inline constexpr char MUST_BE_POSITIVE_IN_CONFIG[] = "' debe ser positivo en config.toml";
inline constexpr char SPAWN_SETTINGS_MUST_BE_POSITIVE[] =
        "spawn_interval_ticks y max_enemies_per_level deben ser positivos";
inline constexpr char ATTACK_RANGE_EXCEEDS_DETECTION[] =
        "attack_range' supera el alcance de detección";
inline constexpr char QUALITY_OUT_OF_RANGE[] = "Calidad fuera de rango para '";
inline constexpr char IN_INITIAL_KIT_STATES[] = "' en initial_kit_states";
inline constexpr char INITIAL_KIT_TOO_BIG[] = "initial_kit tiene más ítems que la hotbar";
inline constexpr char BUY_PRICE_NOT_BELOW_SELL[] = "buy_price debe ser < sell_price en '";
inline constexpr char NPC_NOT_IN_CONFIG[] = "NPC no encontrado en la configuracion";

// --- cheats ---
inline constexpr char INVALID_GOLD_AMOUNT[] = "Invalid gold amount";
inline constexpr char GOLD_UPDATED[] = "Gold updated!";
inline constexpr char INVALID_VALUE[] = "Invalid Value";
inline constexpr char VALUE_UPDATED[] = "value updated!";

// --- jugador e inventario ---
inline constexpr char CANNOT_PICK_UP[] = "can't pick up an item";
inline constexpr char HOTBAR_FULL[] = "hotbar is full";
inline constexpr char EMPTY_HOTBAR_SLOT[] = "empty hotbar slot";
inline constexpr char SLOT_OUT_OF_RANGE[] = "slot out of range";
inline constexpr char SLOT_ITEM_MISMATCH[] = "Slot doesn't match requested item";
inline constexpr char INVALID_ITEM_QUANTITY[] = "invalid item quantity";
inline constexpr char NOT_ENOUGH_ITEMS[] = "Not enough items";
inline constexpr char INVALID_SLOT_SELECTION[] = "can only select slots 0-8";
inline constexpr char SLOT_NOT_SEED[] = "selected slot does not hold a seed";
inline constexpr char NOT_A_SEED[] = "not a seed";
inline constexpr char SLOT_NOT_PICKAXE[] = "selected slot does not hold a pickaxe";
inline constexpr char SLOT_NOT_DECORATION[] = "selected slot does not hold a decoration";

// --- dormir ---
inline constexpr char CANNOT_GO_TO_BED[] = "Cannot go to bed right now";
inline constexpr char ONLY_OWN_BED[] = "You can only sleep in your own bed";
inline constexpr char NOT_IN_BED[] = "You are not in bed";
inline constexpr char SLEEP_ONLY_IN_BED[] = "Can only sleep in bed";

// --- decoraciones y cofres ---
inline constexpr char NO_SPACE_FOR_DECORATION[] = "no space for decoration";
inline constexpr char DECORATION_ALREADY_THERE[] = "there is already a decoration there";
inline constexpr char SOMETHING_IN_THE_WAY[] = "something is in the way";
inline constexpr char NO_DECORATION_THERE[] = "no decoration there";
inline constexpr char DECORATION_OF_ANOTHER_PLAYER[] = "this decoration belongs to another player";
inline constexpr char DECORATION_NOT_PLACEABLE[] = "this decoration can't be placed";
inline constexpr char CANNOT_DECORATE_HERE[] = "can't decorate here";
inline constexpr char NO_CHEST_THERE[] = "no chest there";
inline constexpr char NO_OPEN_CHEST[] = "no open chest";
inline constexpr char CHEST_NOT_EMPTY[] = "chest is not empty";
inline constexpr char CHEST_FULL[] = "chest is full";
inline constexpr char CHEST_OUT_OF_REACH[] = "chest out of reach";
inline constexpr char CHEST_IN_ANOTHER_MAP[] = "chest is in another map";
inline constexpr char EMPTY_CHEST_SLOT[] = "empty chest slot";
inline constexpr char CHEST_SLOT_OUT_OF_RANGE[] = "chest slot out of range";

// --- granja ---
inline constexpr char CANNOT_FERTILIZE_HERE[] = "can't fertilize here";
inline constexpr char CANNOT_PLANT_HERE[] = "can't plant here";
inline constexpr char CANNOT_HARVEST_HERE[] = "can't harvest here";
inline constexpr char POSITION_OCCUPIED[] = "position already occupied";
inline constexpr char NOTHING_TO_WATER[] = "nothing to water here";
inline constexpr char NO_CROP_THERE[] = "no crop at that position";
inline constexpr char CROP_NOT_READY[] = "crop is not ready to harvest";
inline constexpr char CROP_POSITION_OCCUPIED[] = "Crop position already occupied";
inline constexpr char ANIMAL_IN_POSITION[] = "Animal occupies this position";
inline constexpr char ANIMAL_POSITION_OCCUPIED[] = "Animal position already occupied";
inline constexpr char INVALID_ANIMAL_TYPE[] = "Invalid animal type";
inline constexpr char ANIMAL_CAPACITY_EXCEEDED[] = "Animal capacity exceeded";
inline constexpr char NOT_ENOUGH_ANIMAL_POSITIONS[] = "Not enough valid animal positions";
inline constexpr char NOT_ENOUGH_ANIMALS[] = "Not enough animals";
inline constexpr char INCONSISTENT_ANIMAL_COUNT[] = "Inconsistent animal count";
inline constexpr char NO_ANIMAL_THERE[] = "No animal at this position";
inline constexpr char NO_COW_THERE[] = "There is no cow at this position";
inline constexpr char NO_MILK_AVAILABLE[] = "Cow has no milk available";

// --- mercado y NPCs ---
inline constexpr char TRANSACTION_SUCCESSFUL[] = "Successful transaction!";
inline constexpr char NPC_NOT_FOUND[] = "This NPC does not exist";
inline constexpr char INVALID_AMOUNT[] = "Invalid amount";
inline constexpr char INVALID_ITEM_OR_AMOUNT[] = "Invalid item or amount";
inline constexpr char NPC_DOES_NOT_BUY_ITEM[] = "NPC doesn't buy this item";
inline constexpr char NPC_DOES_NOT_PAY_ITEM[] = "NPC doesn't pay for this item";
inline constexpr char NPC_DOES_NOT_SELL_ITEM[] = "This NPC does not sell this item";
inline constexpr char NPC_DOES_NOT_BUY_FROM_CATALOG[] = "This NPC does not buy this item";
inline constexpr char GOLD_LIMIT_EXCEEDED[] = "Gold limit exceeded";
inline constexpr char DOES_NOT_SELL_ITEMS[] = " does not sell items";
inline constexpr char DOES_NOT_SELL_THIS_ITEM[] = " does not sell this item";
inline constexpr char QUANTITY_MUST_BE_POSITIVE[] = "Quantity must be greater than zero";
inline constexpr char NOT_ENOUGH_MONEY[] = "Not enough money to buy this item";

// --- regalos ---
inline constexpr char NOTHING_TO_GIFT[] = "Nothing to gift";
inline constexpr char GIFT_OFFERED_TO[] = "Gift offered to ";
inline constexpr char ALREADY_HAS_PENDING_GIFT[] = " already has a pending gift";
inline constexpr char NO_PENDING_GIFT[] = "You have no pending gift";
inline constexpr char GIFT_REJECTED[] = "Gift rejected";
inline constexpr char REJECTED_YOUR_GIFT[] = " rejected your gift";
inline constexpr char GIFT_ACCEPTED[] = "Gift accepted";
inline constexpr char ACCEPTED_YOUR_GIFT[] = " accepted your gift";
inline constexpr char NO_LONGER_IN_GAME[] = " is no longer in the game";
inline constexpr char GIFT_NO_LONGER_AVAILABLE[] = "The gift is no longer available";
inline constexpr char NO_ROOM_FOR_GIFT[] = " has no room for the gift";
inline constexpr char LEFT_GIFT_CANCELLED[] = " left, the gift was cancelled";
// el cliente compara contra este texto para cerrar la oferta de regalo
inline constexpr char GIFT_CANCELLED[] = "'s gift was cancelled";

// --- centro comunitario ---
inline constexpr char DONATION_RECEIVED[] = "Donation received!";
inline constexpr char BUNDLE_ALREADY_COMPLETED[] = "This bundle is already completed";
inline constexpr char COMBAT_BUNDLE_NOT_DONATABLE[] =
        "The combat bundle is completed by fighting, not donating";
inline constexpr char NOTHING_TO_DONATE[] = "You have nothing to donate to this bundle";
inline constexpr char BUNDLE_WITHOUT_ROOM[] = "Bundle without room";

// --- mina y enemigos ---
inline constexpr char CAN_ONLY_MINE_IN_DUNGEON[] = "can only mine in the dungeon";
inline constexpr char NO_ENEMY_THERE[] = "no enemy at that tile";
inline constexpr char NO_MINERAL_THERE[] = "no mineral at that tile";
inline constexpr char INVALID_MINERAL_TYPE[] = "Invalid mineral type";
inline constexpr char INVALID_MINERAL_CONFIG[] = "Invalid mineral configuration";
inline constexpr char MINERAL_ALREADY_MINED[] = "Mineral was already mined";
inline constexpr char MINERAL_NOT_IN_ROOM[] = "Mineral cannot appear in this room";
inline constexpr char MINERAL_ALREADY_THERE[] = "Position already has a mineral";
inline constexpr char MINERAL_TOO_FAR[] = "Player is too far from mineral";
inline constexpr char NOT_ENOUGH_LEVELS[] = "constructor did not receive enough levels";
inline constexpr char INVALID_SPAWN_SETTINGS[] = "spawn interval and enemy limit must be positive";
inline constexpr char DUNGEON_LEVEL_NOT_FOUND[] = "dungeon level not found: ";
inline constexpr char INVALID_LEVEL_INDEX[] = "level index must be between 1 and 10";
inline constexpr char UNKNOWN_ENEMY_TYPE[] = "unknown enemy type";
inline constexpr char NO_MORE_IDS[] = "No more IDs available";

#endif

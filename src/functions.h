#pragma once
#include <vector>
#include <string>
#include <sstream>
#include <iostream>
#include <map>
#include <experimental/filesystem>
#include <SDL3/SDL.h>

using namespace std;
namespace fs = std::experimental::filesystem;

#ifndef functions_h
#define functions_h

void ShowError(char * title, string message, string log, bool show_sdl_error);

// Split function returns a vector of each split char or item.
vector<string> Split(string const & word, char delim = ' ');
map<string, string> Get_Resources();
map<string, string> GetPaths();

// Lowercased extension including the dot (".png"), or "" when there is none.
string FileExtension(string const & path);

// True for the image formats the editor can load: .bmp through SDL, the rest
// through stb_image.
bool IsImageFile(string const & path);

// The name a tile is known by, from its path under resources/, without the
// extension and always with forward slashes: "resources/tiles/grass.png" gives
// "tiles/grass". Keeping the folder in the name is what lets a whole folder of
// art be dropped in from another project without two "grass" tiles colliding.
string AssetKey(string const & path);

// What that tile's image is called inside an export. The folders in a key
// become part of the filename, since an export keeps every image in one
// directory: "tiles/grass" with a .png source gives "tiles_grass.png".
string AssetFileName(string const & key, string const & source_path);

// The path a saved map gives for a tile's image.
//
// A path that belongs to a game ("assets/tiles/grass.png", relative to the game's
// own folder) is kept as it is, so the map can go straight back to that game.
// Art under resources/assets/ is laid out the way the game has it, so it is
// written the same way. Everything else gets the editor's own export path.
// `previous` is what the opened map said, or empty for a new tile.
string MapAssetPath(string const & map_name, string const & key,
                    string const & source_path, string const & previous);

// Where an export puts the image a map calls `map_path`: under the map's folder.
string ExportedAssetPath(string const & map_name, string const & map_path);

// Where a map's tile image actually is on disk. A map records the path the tool
// that wrote it used, which is not always where the file sits when the map is
// opened here, so three places are tried in order:
//
//   1. exactly as written, from the working directory - a map this editor
//      exported, whose art is under exports/<Map>/assets/
//   2. under the map's own folder - a map that carries its assets with it, which
//      is how a game's own generator writes them ("assets/tiles/grass.png")
//   3. the filename alone under the map's assets/ - art that was flattened into
//      one directory on export while the map still names the folders
//
// Nothing found gives back the path as written, so the failure is reported
// against what the author actually asked for.
string ResolveAssetPath(string const & map_directory, string const & filepath);

#endif /* functions_h */

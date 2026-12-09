#include <string>

// Define the path to the built-in assets folder for the editor
#define EDITOR_BUILTIN_ASSETS_FOLDER "EditorResources"

// Define the path to subfolders within the built-in assets folder
#define MATERIAL_EDITOR_ASSET_FOLDER "Materials"

// Built-in material names
#define BUILT_IN_MATERIAL_FLAT_COLOR MATERIAL_EDITOR_ASSET_FOLDER "\\FlatColor.mat"

namespace GameSmithEditor {
	std::string FindFileWithPrefix(const std::string subFolder, const std::string prefix);
	std::string ResolveEditorResourceFile(const std::string subPath);
};
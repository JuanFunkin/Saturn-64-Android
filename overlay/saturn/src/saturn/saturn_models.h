#ifndef SaturnModels
#define SaturnModels

#include <chrono>
#include <stdio.h>
#include <stdbool.h>

#ifdef __cplusplus
#include <string>
#include <vector>
#include <filesystem>
#include "saturn/saturn_textures.h"

class Model {
    public:
        /* Returns true if the model.json was successfully loaded */
        bool Active;
        int DynOSId = -1;

        std::string FolderName = "Mario";
        std::string FolderPath;

        // Metadata
        std::string Name;
        std::string Author;
        std::string Version = "1.0.0"; // String, so version format can be anything
        std::string Description;
        std::string Type = "mario";

        // Expressions
        std::vector<Expression> Expressions;
        bool CustomEyeSupport = true;
        /* Returns true if the model uses the default /dynos/eyes/ folder for its eye expressions */
        bool UsingVanillaEyes() {
            // Always enabled for non-model Mario
            if (this->DynOSId == -1) return (true);
            // Called for every texture the game binds (hundreds per frame). The two folder checks are cheap on PC but
            // very slow on Android's shared storage, so the answer is cached for a couple of seconds.
            long long now = ModelClockMs();
            if (EyesCheckPath != this->FolderPath || now - EyesCheckedAt > 2000) {
                EyesCheckPath = this->FolderPath;
                EyesCheckedAt = now;
                HasEyesFolder = std::filesystem::is_directory(this->FolderPath + "/expressions/eyes") ||
                                std::filesystem::is_directory(this->FolderPath + "/expressions/eye");
            }
            if (!HasEyesFolder) return (this->Active && this->CustomEyeSupport);
            return false;
        }
        std::string EyesCheckPath;
        long long EyesCheckedAt = -100000;
        bool HasEyesFolder = false;
        static long long ModelClockMs() {
            return std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::steady_clock::now().time_since_epoch()).count();
        }

        // Color Codes
        bool ColorCodeSupport = true;
        bool SparkSupport = false;
        /* Custom color labels as defined in the CC editor */
        struct ColorCodeLabels {
            std::string Hat = "Hat";
            std::string Overalls = "Overalls";
            std::string Gloves = "Gloves";
            std::string Shoes = "Shoes";
            std::string Skin = "Skin";
            std::string Hair = "Hair";
            std::string Shirt = "Shirt";
            std::string Shoulders = "Shoulders";
            std::string Arms = "Arms";
            std::string Pelvis = "Pelvis";
            std::string Thighs = "Thighs";
            std::string Calves = "Calves";
        };
        ColorCodeLabels Colors;
        /* Returns true if the model has its own color code folder */
        bool HasColorCodeFolder() {
            if (!(this->Active && this->ColorCodeSupport)) return false;
            long long now = ModelClockMs();
            if (CcCheckPath != this->FolderPath || now - CcCheckedAt > 2000) {   // cached: see UsingVanillaEyes()
                CcCheckPath = this->FolderPath;
                CcCheckedAt = now;
                HasCcFolder = std::filesystem::is_directory(this->FolderPath + "/colorcodes") ||
                              std::filesystem::exists(this->FolderPath + "/default.gs");
            }
            return HasCcFolder;
        }
        std::string CcCheckPath;
        long long CcCheckedAt = -100000;
        bool HasCcFolder = false;

        bool TorsoRotations = true;

        bool CustomBlinkCycle;

        /* A loose cluster of metadata strings, useful for search indexing */
        std::string SearchMeta() {
            if (!this->Name.empty() && !this->Author.empty())
                return (this->Name + this->Author + this->FolderName);

            return this->FolderName;
        }
        Model() {
            LoadEyesFolder();
        }
};

extern int current_model_id;
extern Model current_model;
extern Model previous_model;
extern std::vector<Model> model_list;

extern bool AnyModelsEnabled();
extern std::vector<Model> GetModelList(std::string);
extern Model LoadModelData(std::string);

#endif
#endif
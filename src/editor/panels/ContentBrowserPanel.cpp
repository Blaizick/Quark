#include "ContentBrowserPanel.hpp"

namespace QuarkEditor{
    void ContentBrowserPanel::init(){
        directoryTextureHandle = Core::instance->resourceManager->load("assets/content-browser/directory.png");
        fileTextureHandle = Core::instance->resourceManager->load("assets/content-browser/file.png");
    }
    void ContentBrowserPanel::draw(){
        ImGui::Begin("Content Browser");

        if (currentDir != projectRootDir){
            if (ImGui::Button("<")) {
                currentDir = Directory::getParentPath(currentDir);
            }
        }

		float panelWidth = ImGui::GetContentRegionAvail().x;
		int columnCount = (int)(panelWidth / CellSize);
		if (columnCount < 1) {
			columnCount = 1;
        }

		ImGui::Columns(columnCount, 0, false);

        ImGui::PushID(0);
        for (auto& dir : Directory::getDirectories(currentDir)){
            std::string nameStr = File::getName(dir);
            
			ImGui::PushID(nameStr.c_str());

            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
			ImGui::PushID(0);
            ImGui::ImageButton(nameStr.c_str(), 
                (ImTextureID)Core::instance->objectManager->get<Texture>(directoryTextureHandle)->texture, 
                { ThumbnailSize, ThumbnailSize }, 
                { 0, 1 }, 
                { 1, 0 }
            );
			ImGui::PopStyleColor();
			if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
			{
                currentDir = dir;
			}
            ImGui::PopID();
            ImGui::TextWrapped(nameStr.c_str());

			ImGui::NextColumn();

            ImGui::PopID();
        }
        ImGui::PopID();
        for (auto& file : Directory::getFiles(currentDir)){
            std::string nameStr = File::getName(file);
            
			ImGui::PushID(nameStr.c_str());

            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
            ImGui::ImageButton(nameStr.c_str(), 
                (ImTextureID)Core::instance->objectManager->get<Texture>(fileTextureHandle)->texture, 
                { ThumbnailSize, ThumbnailSize }, 
                { 0, 1 }, 
                { 1, 0 }
            );
			ImGui::PopStyleColor();
            ImGui::TextWrapped(nameStr.c_str());

			ImGui::NextColumn();

            ImGui::PopID();
        }

		ImGui::Columns(1);

        ImGui::End();
    }
    void ContentBrowserPanel::exit(){

    }
}
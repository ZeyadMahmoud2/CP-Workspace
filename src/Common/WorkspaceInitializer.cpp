#include "ProjectIncludes.h"

// Init Workspace--------------------------------------------------------------------------------------
void init() {
    PWSTR rawPath = nullptr;
    HRESULT result = SHGetKnownFolderPath(FOLDERID_Desktop,0,nullptr,&rawPath);
    fs::path desktopPath(rawPath);
    CoTaskMemFree(rawPath);
    WORKSPACE = desktopPath / L"CP Workspace";
    if (fs::exists(WORKSPACE)) {return;}
    clsFileSystemManager::createD(T_dir());
    clsFileSystemManager::createD(DT_dir());
    clsFileSystemManager::createD(Tidx_dir());
    clsFileSystemManager::createD(Didx_dir());
    clsFileSystemManager::creatF(upsolve_dir());
    clsFileSystemManager::creatF(Tidx_dir() / "Categories.txt");
    clsFileSystemManager::creatF(categories_data());
    clsFileSystemManager::creatF(Didx_dir() / "Days.txt");
}
//---------------------------------------------------------------------------------------------------

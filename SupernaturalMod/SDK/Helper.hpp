#pragma once

namespace Unity{
    namespace Helper
    {
        struct ComponentClassInfo
        {
            Unity::CComponent* component = nullptr;       // 组件实例
            std::string name;                             // 组件名称（来自GetName()）
            std::string namespaceName;                    // 类命名空间
            std::string className;                        // 类名
        };

        inline std::vector<ComponentClassInfo> GetComponentClass(Unity::CGameObject* CObj) {
            std::vector<ComponentClassInfo> result;
            if (!CObj) {
                LOGF(INFO, "CObj is null.");
                return result;
            }
            Unity::il2cppArray<Unity::CComponent*>* allComponents = CObj->GetComponents(UNITY_COMPONENT_CLASS);
            if (!allComponents) {
                LOGF(INFO, "allComponents is null.");
                return result;
            }
            for (unsigned int i = 0; i < allComponents->m_uMaxLength; ++i) {

                Unity::CComponent* component = allComponents->operator[](i);
                if (!component) continue;
                ComponentClassInfo info;
                info.component = component;
                Unity::System_String* componentName = component->GetName();
                info.name = componentName ? componentName->ToString() : "nullptr";
                Unity::il2cppObject* il2cppObj = reinterpret_cast<Unity::il2cppObject*>(component);
                Unity::il2cppClass* componentClass = il2cppObj->m_pClass;

                if (componentClass) {
                    info.namespaceName = !std::string(componentClass->m_pNamespace).empty() ? componentClass->m_pNamespace : "nullptr";
                    info.className = !std::string(componentClass->m_pName).empty() ? componentClass->m_pName : "nullptr";
                }
                else {
                    info.namespaceName = "null";
                    info.className = "null";
                }
                result.push_back(info);
            }
            return result;
        }
    }
}
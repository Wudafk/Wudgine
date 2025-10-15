//#pragma once
//
//#include "Wudgine.Asset.Types/AssetHandle.hpp"
//#include "Wudgine.Asset/Mesh.hpp"
//#include "Wudgine.Asset/Material.hpp"
//#include "Wudgine.Math/Math.hpp"
//
//namespace Wudgine::Render {
//
//    class MeshRenderer {
//    public:
//        // Конструктор, принимающий GUID меша и вектор GUID'ов материалов
//        MeshRenderer(const AssetGUID &meshGuid, const std::vector <AssetGUID> &materialGuids);
//
//        // Геттеры для доступа к ресурсам
//        const AssetHandle <Mesh> &GetMeshHandle() const {
//            return m_meshHandle;
//        }
//
//        const std::vector <AssetHandle<Material>> &GetMaterialHandles() const {
//            return m_materialHandles;
//        }
//
//        // Геттер и сеттер для матрицы трансформации
//        const Math::mat4 &GetTransform() const {
//            return m_transform;
//        }
//
//        void SetTransform(const Math::mat4 &transform) {
//            m_transform = transform;
//        }
//
//        // Проверка, все ли материалы и меш загружены
//        bool IsReady() const;
//
//    private:
//        AssetHandle <Mesh> m_meshHandle;
//        std::vector <AssetHandle<Material>> m_materialHandles;
//        Math::mat4 m_transform;
//    };
//
//}
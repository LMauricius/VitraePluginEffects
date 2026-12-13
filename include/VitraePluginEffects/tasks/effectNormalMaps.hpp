#pragma once

#include "Vitrae/Params/Standard.hpp"
#include "VitraePluginPhongShading/Standard/Params.hpp"
#include "VitraePluginFormGeneration/Standard/Params.hpp"

#include "Vitrae/Assets/FrameStore.hpp"
#include "Vitrae/Assets/Material.hpp"
#include "Vitrae/Assets/Shapes/Mesh.hpp"
#include "Vitrae/Collections/ComponentRoot.hpp"
#include "Vitrae/Collections/TheoryCollection.hpp"
#include "Vitrae/Params/Standard.hpp"
#include "Vitrae/Workgraph/Compositing/ClearRender.hpp"
#include "Vitrae/Workgraph/Compositing/SceneRender.hpp"
#include "Vitrae/Workgraph/Shading/Snippet.hpp"

#include "dynasma/standalone.hpp"

namespace VitraePluginEffects
{
    inline void setupEffectNormalMaps(Vitrae::ComponentRoot &root)
    {
        using namespace Vitrae;

        TheoryCollection &theoryCollection = root.getComponent<TheoryCollection>();

        /*
        VERTEX SHADING
        */

        theoryCollection.registerShaderMethod(
            root.getComponent<ShaderSnippetKeeper>().new_asset({ShaderSnippet::StringParams{
                .inputSpecs =
                    {
                        Vitrae::StandardParam::mat_model,
                        VitraePluginFormGeneration::StandardParam::tangent,
                        VitraePluginFormGeneration::StandardParam::bitangent,
                    },
                .outputSpecs =
                    {
                        {"tangent_world", TYPE_INFO<glm::vec3>},
                        {"bitangent_world", TYPE_INFO<glm::vec3>},
                    },
                .snippet = R"glsl(
                    tangent_world = mat3(mat_model) * tangent;
                    bitangent_world = mat3(mat_model) * bitangent;
                )glsl",
            }}),
            ShaderStageFlag::Vertex);

        /*
        FRAGMENT/GENERIC SHADING
        */

        theoryCollection.registerShaderMethod(
            root.getComponent<ShaderSnippetKeeper>().new_asset({ShaderSnippet::StringParams{
                .inputSpecs =
                    {
                        {"normal_world", TYPE_INFO<glm::vec3>},
                        {"tangent_world", TYPE_INFO<glm::vec3>},
                        {"bitangent_world", TYPE_INFO<glm::vec3>},
                        {"color_normal", TYPE_INFO<glm::vec4>},
                    },
                .outputSpecs =
                    {
                        ParamSpec{.name = "normal_worldPixelMapped",
                                  .typeInfo = TYPE_INFO<glm::vec3>},
                    },
                .snippet = R"glsl(
                    vec2 adj_normal = color_normal.xy * 2.0 - 1.0;
                    normal_worldPixelMapped = -adj_normal.x * tangent_world +
                                              -adj_normal.y * bitangent_world +
                                              (color_normal.z - 0.5) * normal_world;
                )glsl",
            }}),
            ShaderStageFlag::Fragment | ShaderStageFlag::Compute);
        theoryCollection.registerPropertyOption("normal_fragment", "normal_worldPixelMapped");
    }
}
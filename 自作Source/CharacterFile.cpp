#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>

#include "CharacterFile.h"

#include <array>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <limits>
#include <system_error>
#include <vector>

#include "../Character/Character.h"
#include "../Graphics/PaintTexture.h"

namespace
{
    constexpr int kFormatVersion = 1;
    constexpr int kChannelCount = 4;
    constexpr std::size_t kPartCount = static_cast<std::size_t>(CharacterPartType::Count);
    constexpr std::size_t kPixelByteCount = static_cast<std::size_t>(PaintTexture::kWidth) * PaintTexture::kHeight * kChannelCount;

    struct PartData
    {
        glm::vec3 position = glm::vec3(0.0f);
        glm::vec3 rotation = glm::vec3(0.0f);
        glm::vec3 scale = glm::vec3(1.0f);
        glm::vec3 color = glm::vec3(1.0f);
        std::vector<unsigned char> pixels;
    };

    bool IsVectorInRange(const glm::vec3& value, float minimum, float maximum)
    {
        for (int i = 0; i < 3; ++i)
        {
            if (!std::isfinite(value[i]) || value[i] < minimum || value[i] > maximum) {return false;}
        }

        return true;
    }

    bool IsValidPart(const PartData& data)
    {
        return IsVectorInRange(data.position, CharacterFile::kMinimumPosition, CharacterFile::kMaximumPosition)
            && IsVectorInRange(data.rotation, CharacterFile::kMinimumRotation, CharacterFile::kMaximumRotation)
            && IsVectorInRange(data.scale, CharacterFile::kMinimumScale, CharacterFile::kMaximumScale)
            && IsVectorInRange(data.color, 0.0f, 1.0f);
    }

    void WriteVector(std::ostream& output, const glm::vec3& value)
    {
        output << value.x << ' ' << value.y << ' ' << value.z << ' ';
    }

    bool ReadVector(std::istream& input, glm::vec3& value)
    {
        input >> value.x >> value.y >> value.z;
        return !input.fail();
    }
}

std::filesystem::path CharacterFile::GetDefaultPath()
{
    constexpr DWORD kPathCapacity = 32768;
    wchar_t filename[kPathCapacity] = {};
    const DWORD length = GetModuleFileNameW(nullptr, filename, kPathCapacity);
    if (length == 0 || length >= kPathCapacity) {return std::filesystem::path();}

    return std::filesystem::path(filename).parent_path() / L"CharacterLabSave.clab";
}

//保存処理
bool CharacterFile::Save(const Character& character, const std::filesystem::path& path, std::string& message)
{
    if (path.empty())
    {
        message = "SAVE PATH ERROR";
        return false;
    }

    const std::array<CharacterPart, static_cast<std::size_t>(CharacterPartType::Count)>& parts = character.GetParts();
    std::array<PartData, kPartCount> data;

    for (std::size_t i = 0; i < parts.size(); ++i)
    {
        data[i].position = parts[i].GetPosition();
        data[i].rotation = parts[i].GetRotation();
        data[i].scale = parts[i].GetScale();
        data[i].color = parts[i].GetColor();

        const std::vector<unsigned char>& pixels = parts[i].GetPaintTexture().GetPixels();
        if (!IsValidPart(data[i]) || pixels.size() != kPixelByteCount)
        {
            message = "INVALID SETTINGS";
            return false;
        }

        data[i].pixels = pixels;
    }

    std::filesystem::path temporaryPath = path;
    temporaryPath += L".tmp";

    std::filesystem::path backupPath = path;
    backupPath += L".bak";

    std::ofstream output(temporaryPath, std::ios::binary | std::ios::trunc);
    if (!output)
    {
        message = "SAVE OPEN ERROR";
        return false;
    }

    output << std::setprecision(std::numeric_limits<float>::max_digits10);
    output << "CHARACTERLAB " << kFormatVersion << ' ' << kPartCount << ' ';
    output << PaintTexture::kWidth << ' ' << PaintTexture::kHeight << ' ' << kChannelCount << '\n';

    for (std::size_t i = 0; i < data.size(); ++i)
    {
        output << i << ' ';
        WriteVector(output, data[i].position);
        WriteVector(output, data[i].rotation);
        WriteVector(output, data[i].scale);
        WriteVector(output, data[i].color);
        output << '\n';
    }

    output << "PIXELS\n";

    for (std::size_t i = 0; i < data.size(); ++i)
    {
        output.write(reinterpret_cast<const char*>(data[i].pixels.data()), static_cast<std::streamsize>(data[i].pixels.size()));
    }

    output.close();
    if (!output)
    {
        message = "SAVE WRITE ERROR";
        return false;
    }

    //書込み完了まで前回の保存を保持
    std::error_code error;
    const bool hadPreviousFile = std::filesystem::exists(path, error);
    if (error)
    {
        message = "SAVE CHECK ERROR";
        return false;
    }

    if (hadPreviousFile)
    {
        std::filesystem::remove(backupPath, error);
        if (error)
        {
            message = "BACKUP ERROR";
            return false;
        }

        std::filesystem::rename(path, backupPath, error);
        if (error)
        {
            message = "BACKUP ERROR";
            return false;
        }
    }

    std::filesystem::rename(temporaryPath, path, error);
    if (error)
    {
        if (hadPreviousFile)
        {
            std::error_code restoreError;
            std::filesystem::rename(backupPath, path, restoreError);
            if (restoreError)
            {
                message = "BACKUP KEPT";
                return false;
            }
        }

        message = "SAVE COMMIT ERROR";
        return false;
    }

    message = "SAVED";
    return true;
}

//読込処理
bool CharacterFile::Load(Character& character, const std::filesystem::path& path, std::string& message)
{
    if (path.empty())
    {
        message = "LOAD PATH ERROR";
        return false;
    }

    std::ifstream input(path, std::ios::binary);
    if (!input)
    {
        message = "LOAD OPEN ERROR";
        return false;
    }

    std::string magic;
    int version = 0;
    int partCount = 0;
    int width = 0;
    int height = 0;
    int channels = 0;

    if (!(input >> magic >> version >> partCount >> width >> height >> channels))
    {
        message = "INVALID FILE";
        return false;
    }

    if (magic != "CHARACTERLAB" || version != kFormatVersion || partCount != static_cast<int>(kPartCount) || width != PaintTexture::kWidth || height != PaintTexture::kHeight || channels != kChannelCount)
    {
        message = "INVALID FORMAT";
        return false;
    }

    std::array<PartData, kPartCount> data;

    for (std::size_t i = 0; i < data.size(); ++i)
    {
        int storedIndex = -1;
        if (!(input >> storedIndex) || storedIndex != static_cast<int>(i))
        {
            message = "INVALID PART";
            return false;
        }

        if (!ReadVector(input, data[i].position) || !ReadVector(input, data[i].rotation) || !ReadVector(input, data[i].scale) || !ReadVector(input, data[i].color))
        {
            message = "INVALID VALUES";
            return false;
        }

        if (!IsValidPart(data[i]))
        {
            message = "INVALID VALUES";
            return false;
        }
    }

    std::string marker;
    if (!(input >> marker) || marker != "PIXELS")
    {
        message = "INVALID PIXELS";
        return false;
    }

    //RGBAの前の改行だけ読む
    if (input.get() != '\n')
    {
        message = "INVALID PIXELS";
        return false;
    }

    for (std::size_t i = 0; i < data.size(); ++i)
    {
        data[i].pixels.resize(kPixelByteCount);
        input.read(reinterpret_cast<char*>(data[i].pixels.data()), static_cast<std::streamsize>(kPixelByteCount));
        if (!input)
        {
            message = "INCOMPLETE PIXELS";
            return false;
        }
    }

    //全データ検証後に反映
    std::array<CharacterPart, static_cast<std::size_t>(CharacterPartType::Count)>& parts = character.GetParts();

    for (std::size_t i = 0; i < parts.size(); ++i)
    {
        parts[i].SetPosition(data[i].position);
        parts[i].SetRotation(data[i].rotation);
        parts[i].SetScale(data[i].scale);
        parts[i].SetColor(data[i].color);
        parts[i].GetPaintTexture().GetPixels() = data[i].pixels;
        parts[i].GetPaintTexture().Upload();
    }

    message = "LOADED";
    return true;
}

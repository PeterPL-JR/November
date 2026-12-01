#pragma once

#include <string>

namespace nov {
    class Error {
    public:
        explicit Error(std::string content);
        virtual ~Error() = default;

        [[nodiscard]] const std::string& get_content() const;
    protected:
        const std::string content;
    };

    class SimpleError : public Error {
    public:
        explicit SimpleError(std::string content);

        void show(const std::string& file_path) const;
    };

    namespace Err {
        inline static const SimpleError FILE_NOT_FOUND_ERROR = SimpleError("File not found");
    }
}
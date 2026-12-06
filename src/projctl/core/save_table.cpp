#include "projctl.hpp"

#include "row.hpp"
#include "style.hpp"
#include "render_helper.hpp"

#include <fstream>
#include <string>
#include <expected>
#include <filesystem>
#include <vector>
#include <system_error>
#include <format>

auto ProjCtl::save_table(const std::string& name, const std::vector<TableField>& rows, const std::vector<Row>& table) const -> std::expected<void, std::string> {
	std::error_code error;

	const std::filesystem::path path = data_path.parent_path() / (name + ".ini.tmp");
	const std::filesystem::path temp_path = {path.string() + ".tmp"};

	{
		std::ofstream file{temp_path};

		for (const Row& row : table) {
			file << "[" << RenderHelper::cell_text(row, TableField::Title) << "]\n";
			for (const TableField field : rows) {
				file << RenderHelper::field_name(field) << "=" << RenderHelper::cell_text(row, field) << "\n";
			}
		}

		file.close();
		if (!file) {
			std::filesystem::remove(temp_path, error);
			return std::unexpected(
				std::format(
					"{}{}Couldn't write to: {}{}{}",
					paint(config.colors.error),
					Style::CROSS,
					paint(config.colors.path),
					temp_path.string(),
					reset()
				)
			);
		}
	}

	std::filesystem::rename(temp_path, data_path, error);
	if (error) {
		return std::unexpected(
			std::format(
				"{}{}Couldn't save {}{}{}: {}{}",
				paint(config.colors.error),
				Style::CROSS,
				paint(config.colors.path),
				data_path.string(),
				paint(config.colors.error),
				error.message(),
				reset()
			)
		);
	}
	return {};
}

#include "projctl.hpp"

#include "command.hpp"
#include "style.hpp"
#include "projectcontent.hpp"
#include "githostinterface.hpp"

#include <format>
#include <string>
#include <expected>

auto ProjCtl::handle(const Cmd::GH::Issue::Save& cmd) -> ResultString {
	const std::expected project = project_find(cmd.name);
	if (!project) {
		return std::unexpected(project.error());
	}

	const ProjectContent& content      = (*project)->second;
	const std::string&    project_name = (*project)->first;

	const std::expected list = GitHostInterface::issue_list(content.path);
	if (!list) {
		return std::unexpected(
				std::format(
					"{}{}Couldn't list issues for {}{}{}: {}{}",
					paint(config.colors.error),
					symbol(Style::Mark::Cross),
					paint(config.colors.name),
					project_name,
					paint(config.colors.error),
					list.error(),
					reset()
					)
				);
	}

	if (list->empty()) {
		return std::format("{}No issues{}", paint(config.colors.header), reset());
	}

	const std::expected saved = save_table(project_name);
	if (!saved) {
		return std::unexpected(saved.error());
	}

	return std::format(
			"{}{}Saved issues for {}{}{}",
			Style::MARGIN,
			paint(config.colors.header),
			paint(config.colors.name),
			project_name,
			reset()
			);
}

#pragma once

#include <filesystem>
#include <optional>
#include <string>
#include <variant>

namespace Cmd {

	struct Version {};

	struct Unknown {
		std::string message;
	};

	namespace Base {

		struct List {
			bool gits_only  = false;
			bool names_only = false;
		};

		struct Path {
			std::optional<std::string> name;
		};

		struct Add {
			std::optional<std::string>           name;
			std::optional<std::filesystem::path> path;
		};

		struct Remove {
			std::string name;
		};

		struct Open {
			std::optional<std::string> name;
		};

		struct Build {
			std::optional<std::string> name;
		};

		struct Run {
			std::optional<std::string> name;
		};

	} // namespace Base

	namespace Git {

		struct Status {
			std::optional<std::string> name;
			bool                       all = false;
		};

		struct Commit {
			std::optional<std::string> name;
			std::optional<std::string> message;
			bool                       tracked_only = false;
		};

		struct Push {
			std::optional<std::string> name;
			bool                       branch_upstream = false;
		};

		struct Pull {
			std::optional<std::string> name;
			bool                       all = false;
		};

		struct Fetch {
			std::optional<std::string> name;
			bool                       all = false;
		};

		struct Branch {
			std::optional<std::string> name;
			std::optional<std::string> branch_name;
		};

		struct Merge {
			std::optional<std::string> name;
		};

		struct Log {
			std::optional<std::string> name;
			bool                       oneline = false;
		};

		struct Diff {
			std::optional<std::string>           name;
			std::optional<std::filesystem::path> path;
		};

	} // namespace Git

	// TODO Split that to Issue and Request subnamespaces?
	namespace GH {

		struct Status {};

		struct RepoList {};

		namespace Issue {

			struct List {
				std::optional<std::string> name;
				bool                       all = false;
			};

			struct Save {
				std::optional<std::string> name;
				bool                       all = false;
			};

			struct Create {
				std::optional<std::string> name;
			};

			struct Edit {
				std::optional<std::string> name;
				int                        number = 0;
			};

			struct View {
				std::optional<std::string> name;
				int                        number = 0;
			};

			struct Close {
				std::optional<std::string> name;
				int                        number = 0;
			};

		} // namespace Issue

		namespace Request {

			struct List {
				std::optional<std::string> name;
				bool                       all = false;
			};

			struct Save {
				std::optional<std::string> name;
				bool                       all = false;
			};

			struct Create {
				std::optional<std::string> name;
			};

			struct Edit {
				std::optional<std::string> name;
				int                        number = 0;
			};

			struct View {
				std::optional<std::string> name;
				int                        number = 0;
			};

			struct Close {
				std::optional<std::string> name;
				int                        number = 0;
			};

			struct Merge {
				std::optional<std::string> name;
			};

		} // namespace Request

	} // namespace GH

} // namespace Cmd

// clang-format off
using Command = std::variant<
	Cmd::Unknown,
	Cmd::Version,
	Cmd::Base::List,
	Cmd::Base::Path,
	Cmd::Base::Add,
	Cmd::Base::Remove,
	Cmd::Base::Open,
	Cmd::Base::Build,
	Cmd::Base::Run,
	Cmd::Git::Status,
	Cmd::Git::Commit,
	Cmd::Git::Push,
	Cmd::Git::Pull,
	Cmd::Git::Fetch,
	Cmd::Git::Branch,
	Cmd::Git::Merge,
	Cmd::Git::Log,
	Cmd::Git::Diff,
	Cmd::GH::Status,
	Cmd::GH::RepoList,
	Cmd::GH::Issue::List,
	Cmd::GH::Issue::Save,
	Cmd::GH::Issue::Create,
	Cmd::GH::Issue::Edit,
	Cmd::GH::Issue::View,
	Cmd::GH::Issue::Close,
	Cmd::GH::Request::List,
	Cmd::GH::Request::Save,
	Cmd::GH::Request::Create,
	Cmd::GH::Request::Edit,
	Cmd::GH::Request::View,
	Cmd::GH::Request::Close,
	Cmd::GH::Request::Merge
	>;
// clang-format on

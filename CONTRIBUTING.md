# Contributing to sparq

First off, thanks for taking the time to contribute!

All types of contributions are encouraged and valued. See the [Table of Contents](#table-of-contents) for different ways to help and details about how this project handles them. Please make sure to read the relevant section before making your contribution. It will make it a lot easier for us maintainers and smooth out the experience for all involved. The community looks forward to your contributions.

> And if you like the project, but just don't have time to contribute, that's fine. There are other easy ways to support the project and show your appreciation, which we would also be very happy about:
> - Star the project
> - Refer this project in your project's readme
> - Mention the project at local meetups and tell your friends/colleagues

## Table of Contents

- [Code of Conduct](#code-of-conduct)
- [I Have a Question](#i-have-a-question)
  - [I Want To Contribute](#i-want-to-contribute)
  - [Reporting Bugs](#reporting-bugs)
  - [Suggesting Enhancements](#suggesting-enhancements)
- [Writing firmware](#writing-firmware)
- [Styleguides](#styleguides)
  - [Commit Messages](#commit-messages)
- [Join The Project Team](#join-the-project-team)


## Code of Conduct

This project and everyone participating in it is governed by the
[sparq Code of Conduct](https://github.com/42dotmk/sparq/blob/production/CODE_OF_CONDUCT.md).
By participating, you are expected to uphold this code. Please report unacceptable behavior
to <vasilaki@totsili.com>.


## I Have a Question

> If you want to ask a question, we assume that you have read the available [Wiki](https://github.com/42dotmk/sparq/wiki).

Before you ask a question, it is best to search for existing [Issues](https://github.com/42dotmk/sparq/issues) that might help you. In case you have found a suitable issue and still need clarification, you can write your question in this issue. It is also advisable to search the internet for answers first.

If you then still feel the need to ask a question and need clarification, we recommend the following:

- Open an [Issue](https://github.com/42dotmk/sparq/issues/new).
- Provide as much context as you can about what you're running into.
- Provide project and platform versions (vcpkg, esp-idf, etc), depending on what seems relevant.

We will then take care of the issue as soon as possible.

## I Want To Contribute

> ### Legal Notice 
> When contributing to this project, you must agree that you have authored 100% of the content, that you have the necessary rights to the content and that the content you contribute may be provided under the project licence.

### Reporting Bugs

#### Before Submitting a Bug Report

A good bug report shouldn't leave others needing to chase you up for more information. Therefore, we ask you to investigate carefully, collect information and describe the issue in detail in your report. Please complete the following steps in advance to help us fix any potential bug as fast as possible.

- Make sure that you are using the latest version.
- Determine if your bug is really a bug and not an error on your side e.g. using incompatible environment components/versions (Make sure that you have read the [documentation](https://github.com/42dotmk/sparq/wiki). If you are looking for support, you might want to check [this section](#i-have-a-question)).
- To see if other users have experienced (and potentially already solved) the same issue you are having, check if there is not already a bug report existing for your bug or error in the [bug tracker](https://github.com/42dotmk/sparq/issues?q=label%3Abug).
- Also make sure to search the internet (including Stack Overflow) to see if users outside of the GitHub community have discussed the issue.
- Collect information about the bug:
  - Stack trace (Traceback)
  - OS, Platform and Version (Windows, Linux, macOS, x86, ARM)
  - Version of the compiler, runtime environment, package manager, depending on what seems relevant.
  - Possibly your input and the output
  - Can you reliably reproduce the issue? And can you also reproduce it with older versions?

#### How Do I Submit a Good Bug Report?

> You must never report security related issues, vulnerabilities or bugs including sensitive information to the issue tracker, or elsewhere in public. Instead sensitive bugs must be sent by email to <vasilaki@totsili.com>.

We use GitHub issues to track bugs and errors. If you run into an issue with the project:

- Open an [Issue](https://github.com/42dotmk/sparq/issues/new). (Since we can't be sure at this point whether it is a bug or not, we ask you not to talk about a bug yet and not to label the issue.)
- Explain the behavior you would expect and the actual behavior.
- Please provide as much context as possible and describe the *reproduction steps* that someone else can follow to recreate the issue on their own. This usually includes your code. For good bug reports you should isolate the problem and create a reduced test case.
- Provide the information you collected in the previous section.

Once it's filed:

- The project team will label the issue accordingly.
- A team member will try to reproduce the issue with your provided steps. If there are no reproduction steps or no obvious way to reproduce the issue, the team will ask you for those steps and mark the issue as `needs-repro`. Bugs with the `needs-repro` tag will not be addressed until they are reproduced.
- If the team is able to reproduce the issue, it will be marked `needs-fix`, as well as possibly other tags (such as `critical`) and the issue will be left to be [implemented by someone](#your-first-code-contribution).

### Suggesting Enhancements

This section guides you through submitting an enhancement suggestion for sparq, **including completely new features and minor improvements to existing functionality**. Following these guidelines will help maintainers and the community to understand your suggestion and find related suggestions.

#### Before Submitting an Enhancement

- Make sure that you are using the latest version.
- Read the [wiki](https://github.com/42dotmk/sparq/wiki) carefully and find out if the functionality is already covered, maybe by an individual configuration.
- Perform a [search](https://github.com/42dotmk/sparq/issues) to see if the enhancement has already been suggested. If it has, add a comment to the existing issue instead of opening a new one.
- Find out whether your idea fits with the scope and aims of the project. It's up to you to make a strong case to convince the project's developers of the merits of this feature. Keep in mind that we want features that will be useful to the majority of our users and not just a small subset. If you're just targeting a minority of users, consider writing an add-on/plugin library.

#### How Do I Submit a Good Enhancement Suggestion?

Enhancement suggestions are tracked as [GitHub issues](https://github.com/42dotmk/sparq/issues).

- Use a **clear and descriptive title** for the issue to identify the suggestion.
- Provide a **step-by-step description of the suggested enhancement** in as many details as possible.
- **Describe the current behavior** and **explain which behavior you expected to see instead** and why. At this point you can also tell which alternatives do not work for you.
- You may want to **include screenshots or screen recordings** which help you demonstrate the steps or point out the part which the suggestion is related to. You can use [LICEcap](https://www.cockos.com/licecap/) to record GIFs on macOS and Windows, and the built-in [screen recorder in GNOME](https://help.gnome.org/users/gnome-help/stable/screen-shot-record.html.en) or [SimpleScreenRecorder](https://github.com/MaartenBaert/ssr) on Linux.
- **Explain why this enhancement would be useful** to most sparq users. You may also want to point out the other projects that solved it better and which could serve as inspiration.

## Writing firmware

sparq runs on small chips, so its code follows seven rules. [How sparq is built](Documentation/Architecture.md)
explains them in more detail.

1. **sparq is one library.** Add every new source file to `cmake/SparqSources.cmake`, which the PC, ESP-IDF
   and Zephyr builds all read. Never list it anywhere else.
2. **Every file has one obvious home.** Interfaces go in `HardwareAbstractionLayer`. A file that includes
   an SDK header goes in `PlatformAbstractionLayer` (or in `OperatingSystemAbstractionLayer/Backend`
   for threads and logging). Everything else goes in `Drivers`.
3. **The board initializes, everyone else just uses.** Only concrete hardware classes have `initialize()`, and
   only board code calls it. Interfaces never have `initialize()`.
4. **What cannot fail returns nothing.** Once a pin is initialized, setting it returns `void`. Anything that
   talks to another chip returns `sparq::Result`.
5. **No heap, no exceptions and no RTTI in firmware.** Long-lived objects are `static`. Interfaces have a
   protected destructor.
6. **Logic knows nothing about hardware or threads.** Code that decides something takes inputs and returns
   outputs, so that it can be tested on a PC.
7. **No `#if` to choose a platform.** The build picks the folder instead.

Before you open a pull request, build and run the tests on the PC (see
[Getting started](Documentation/GettingStarted.md)), and check the formatting with `clang-format` 19:
`clang-format --dry-run --Werror <file>`. You can also install the [pre-commit](https://pre-commit.com/)
hook once with `pre-commit install`; it runs the same formatting check on staged `.hpp` and `.cpp` files
before each commit. GitHub runs the same checks, and also builds the firmware examples.

## Styleguides
### Commit Messages
- Use semantic forewords such as `feature:`, `fix:`, `documentation:` and `refactor:` before writing the detailed commit message
- Write detailed commit description, preferably using bulleted(multilevel) lists

## Join The Project Team
https://discord.gg/CjUWSh98y

# How to edit the basic visual appearance of the website

Off the bat, note that any additional displaying of data or tables will require new code in the backend and hence cannot be done here.

## 1. Get a GitHub account

## 2. Download Visual Studio Code (VS Code)

Once downloaded and installed, follow these instructions up to, but not including, the header "Editor Integration": [code.visualstudio.com/docs/editor/github](https://code.visualstudio.com/docs/editor/github)

You may have to be added as a collaborator on the project if you just got a GitHub account, please contact me to do that for you.

This is the repository you should clone (the website is in its `web` folder): [github.com/crstnn/NowcastingTheUSOutputGap](https://github.com/crstnn/NowcastingTheUSOutputGap)

Note that you must install the GitHub extension in VS Code in order for this to work (detailed in the first link, at the top of the page).

Also note that you should keep track of where the repository is saved locally on your computer.

## 3. Edit HTML

![VS Code explorer showing index.html, plotly, README.md, script.js and style.css](images/frontend-vscode-explorer.png)

Within the file structure you should see something like the above image (have the "two pages" button selected in order to see this menu, shown by the first arrow). Open the `web` folder and navigate to `index.html`. This contains most of the visual logic for the frontend and should be all you need to edit the text. There is also a fair portion of logic in `script.js` but do not change this unless you are familiar with the code's inner workings.

Do not edit any file name prefixed with "plotly".

As for navigating within `index.html`: it is best to Ctrl+F for the text you would like to replace and then replace it directly. In HTML a full line break is done with `<br>`, sometimes you may need 2 of these in order to display a whole paragraph separation. In many ways HTML can be thought of like LaTeX as they are both markup languages. As a general rule do not delete any syntax highlighted text in the HTML file unless it is a line break (`<br>`) or unless you are familiar with HTML, as you risk breaking a component of the website. There is no further detail on other HTML syntax here in order to avoid an overly long instruction set. If there are any additional adjustments needed, beyond just a text change, there are plenty of good tutorials online or you are also welcome to contact me.

Earlier it was mentioned that you should keep track of where the repository is locally. This is because you can test the changes locally without needing to push to the live website. It can simply be done by finding the `index.html` file in your OS's file explorer (not in VS Code) and double clicking on it. Any subsequent (local) change may need a refresh to show.

Ensure that it is tested out locally before pushing.

## 4. Committing the update to the live website

`main` only takes pull requests, so commit your change on a new branch, push it and open a pull request. This article details the committing and pushing steps quite well:
[How to commit and push your changes to your GitHub repository in VS Code](https://zeroesandones.medium.com/how-to-commit-and-push-your-changes-to-your-github-repository-in-vscode-77a7a3d7dd02)

Start the pull request's title with `fix(web): ` for a correction or `feat(web): ` for something new, e.g. `fix(web): correct the link to the paper`. A title starting with `docs:` or `chore:` won't update the site. Once the checks pass, press "Squash and merge".

Commit messages and pull requests can be seen publicly. The update on the live website takes a few minutes.

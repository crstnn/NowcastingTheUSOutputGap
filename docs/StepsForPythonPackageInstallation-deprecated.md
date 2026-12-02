# How to run the MATLAB code to update the database/website via a homemade Python package

> Deprecated: the site no longer uses the MATLAB Python package. For the current process see [StepsForUpdatingBackendCode.md](StepsForUpdatingBackendCode.md). Kept for reference only.

### Skip to step 7 if steps 1-6 have already been done

1. Download the latest version of Python 3.8 from here: <https://www.python.org/downloads/>
   - Follow the installation steps.
   - It must be Python 3.8 in order for the MATLAB code to Python package conversion to work.
2. Define the environment variable (in PATH), check that it doesn't already exist.
   - It normally looks something like this: `C:\<DIRECTORY WHERE YOU HAVE INSTALLED PYTHON>\Python38\Scripts`
   - Windows steps: <https://www.architectryan.com/2018/03/17/add-to-the-path-on-windows-10/>
3. Download MATLAB Runtime here: <https://au.mathworks.com/products/compiler/matlab-runtime.html> (note that it does not need a licence)
   - You may need to set the environment variable in PATH like mentioned above but instead it'll be in a directory like this: `C:\<WHERE YOU HAVE INSTALLED MATLAB OR RUNTIME>\MATLAB\R2021a\runtime\win64`
4. Open up your command prompt or terminal and write:
   ```
   pip install sqlalchemy
   pip install numpy
   pip install pandas
   pip install matlab
   pip install requests
   ```
5. Download the code from crstnn's GitHub.
6. Navigate to the directory where the downloaded code is currently. Then, write "powershell" where the red arrow suggests.

   ![File Explorer in the repository folder, with an arrow at the address bar](images/python-package-powershell-from-folder.png)
7. Type into PowerShell (this is to install the converted MATLAB Python package):
   ```
   python ./outputGapPythonPackage/setup.py install
   ```
8. Type into PowerShell:
   ```
   python doNowcast_PythonPackage_.py
   ```
9. Wait until the terminal says "nowcast model run successful" (no more than 3 minutes). The database will have populated and the nowcast run with today's data.

# How to convert MATLAB code to a Python package (in order for it to work with the website)

1. Open MATLAB, navigate to "APPS". Then open "Library Compiler". If this is not visible you may need to install the add-on ("Home" -> "Add-Ons").

   ![MATLAB Apps tab with an arrow at Library Compiler](images/python-package-library-compiler.png)
2. Within the "Library Compiler" select "Python Package" and then click the + and add `gap_calc.m` as the exported function.

   It should look like this. Please rename the field where the red arrow is pointing to as "nowcaster" if you haven't already.

   ![Library Compiler with Python Package selected, gap_calc.m exported and the library named nowcaster](images/python-package-compiler-settings.png)
3. Click "Package". Now, copy the contents of the "for_redistribution_files_only" folder from the newly created "nowcaster" folder into the folder "outputGapPythonPackage" where the Python code that has been downloaded is.
4. Now go to step 7 in "How to run the MATLAB code to update the database/website via a homemade Python package".

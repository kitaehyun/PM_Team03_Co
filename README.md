# Team 03 Project
All below content is for teammates.
### DO NOT modify config files without saying anyting.

Current setup:
- C++
- SFML
- CMake
- Docker
- Save file support

## Build & Run
Use following commands to build and run the project.

### Option 1: Use the probuilt Docker image
```bash
docker pull j00ny0un9/team_03_project:0.1.0
bash scripts/build.sh
bash scripts/run.sh
```

### Option 2: Build the Docker image locally 
Use this if the Docker image is not available or if docker/Dockerfile has been changed. 

Additionally, if you choose to use option 2, be sure each "*.sh" files' IMAGE name is changed properly.(All IMAGE name should be same.)
```bash
bash docker/docker_build.sh
bash scripts/build.sh
bash scripts/run.sh
```

## Code
All the code is temporary. So, you don't have to follow the stucture of them.

## github
Don't use main branch as possible as you can.

Basic workflow:
If this is your first time,
```bash
git clone https://github.com/2026-Spring-PM/Team_03.git
```
Before starting work:
```bash
git pull origin main
```
For new features, create a branch:
```bash
git checkout -b feature/your-feature-name
```
After editing code:
```bash
bash scripts/build.sh
bash scripts/run.sh
git status
git add .
git commit -m "Description"
git push origin feature/your-feature-name
```

Don't merge yourself's PR to main, at least one teammate should cheak if it works properly.
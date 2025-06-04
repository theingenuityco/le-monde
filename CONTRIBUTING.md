# Contributing to Le Monde 🤝

Thank you for your interest in contributing to Le Monde! This project uses a multi-license approach, so please read this guide carefully to understand how contributions work.

## 🏗️ Project Structure & Licensing

Le Monde consists of multiple components with different licenses:

| Component | License | Purpose | Contribution Level |
|-----------|---------|---------|-------------------|
| **[libgame](libs/libgame/)** | MIT | Game utilities | 🟢 Open to all |
| **[libneatga](libs/libneatga/)** | MIT | NEAT algorithm | 🟢 Open to all |
| **Le Monde App** | Custom Research | Main simulation | 🟡 Review required |

## ⚖️ Understanding Repository Protection & Licensing

### 🔒 **Your Repository is Always Protected**

**Important**: "Open to all" does **NOT** mean contributors can directly modify this repository. Following [GitHub's standard open source model](https://docs.github.com/articles/licensing-a-repository), all contributions follow a secure process:

```bash
# Standard Contribution Workflow (Repository Owner Always in Control):

1. Fork        → Contributor creates their own copy of your repo
2. Clone       → They work on their own fork (not your repo)
3. Change      → They make changes in their own repository  
4. Push        → They push to their fork (not your repo)
5. Pull Request → They request you merge their changes
6. Review      → YOU decide whether to accept or reject
7. Merge       → Only YOU can merge into your repository
```

### 🎯 **What "Open to All" Actually Means**

| Term | What It Means | What It Does NOT Mean |
|------|---------------|----------------------|
| **🟢 Open to all** | • Welcome contributions from anyone<br>• Lower barriers to participation<br>• Encourage community involvement | • ❌ Direct write access to your repo<br>• ❌ Automatic acceptance of changes<br>• ❌ Loss of project control |
| **🟡 Review required** | • Discussion encouraged before major changes<br>• Stricter evaluation criteria<br>• Focus on research/educational goals | • ❌ Rejection of all contributions<br>• ❌ Closed development<br>• ❌ No community input |

### 📋 **License Impact on Contributions**

#### **MIT Licensed Components** (libgame, libneatga)
- **Welcoming approach**: Encourage diverse contributions
- **Faster review**: Fewer legal considerations  
- **Commercial friendly**: Contributors know their work can be used anywhere
- **Broad impact**: Libraries benefit entire development community

#### **Custom Licensed Application** (Le Monde)
- **Thoughtful approach**: Require discussion for major changes
- **Research focus**: Evaluate educational and scientific impact
- **Compatibility**: Ensure changes don't break existing functionality
- **Academic orientation**: Align with research and education goals

### 🛡️ **Additional Repository Protections Available**

You can add extra safeguards to your repository:
- **Branch protection rules** - Require reviews before merging
- **Required status checks** - Automated testing must pass  
- **Restrict direct pushes** - Only maintainers can push to main
- **Required reviewers** - Multiple approvals needed

As noted in the [Open Source Guide](https://opensource.guide/legal/), [public repositories are not automatically open source](https://opensource.guide/legal/#are-public-github-projects-open-source) - you maintain full control over what gets accepted into your project.

## 🚀 Getting Started

### 1. Fork and Clone

```bash
# Fork the repository on GitHub
git clone https://github.com/your-username/le-monde-c.git
cd le-monde-c
```

### 2. Set Up Development Environment

```bash
# Install dependencies
./vcpkg install

# Configure build
cmake --preset=default

# Build project
cmake --build build
```

### 3. Run Tests

```bash
cd build
ctest .
```

## 🎯 Types of Contributions

### 🔧 **Bug Fixes** (All Components)
- Report bugs via GitHub Issues
- Include reproduction steps
- Test fixes thoroughly
- All bug fixes welcome!

### ✨ **New Features**

#### **MIT Libraries** (libgame, libneatga)
- **Open contribution** - all features welcome
- Focus on making libraries more useful
- Maintain backward compatibility
- Add tests for new features

#### **Le Monde Application**
- **Requires discussion** - open an issue first
- Must respect research/education focus
- Consider backward compatibility carefully
- Major features need design review

### 📚 **Documentation**
- **All components welcome improvements**
- Code comments and API documentation
- Usage examples and tutorials
- README improvements

### 🧪 **Testing**
- Unit tests for libraries
- Integration tests for main application
- Performance benchmarks
- All testing contributions valuable!

## 📋 Contribution Guidelines

### **Code Style**

- **C++20** features encouraged
- **Modern practices** (RAII, smart pointers, etc.)
- **Consistent formatting** (use .clang-format)
- **Clear naming** and documentation

### **Commit Messages**

```
type(scope): brief description

Detailed explanation if needed

Fixes #issue-number
```

Examples:
- `feat(libgame): add new camera zoom controls`
- `fix(libneatga): resolve memory leak in population`
- `docs(readme): update build instructions`

### **Pull Request Process**

1. **Create feature branch**: `git checkout -b feature/your-feature`
2. **Make changes** with tests
3. **Update documentation** if needed
4. **Test thoroughly** on your system
5. **Submit PR** with clear description

### **Review Process**

- **MIT Libraries**: Quick review for basic quality
- **Main Application**: More thorough review for compatibility
- **All components**: Must pass CI/CD checks

## 🎮 **Contributing to libgame**

The game utilities library welcomes contributions:

### **Areas for Improvement:**
- Camera system enhancements
- New input handling features
- Graphics optimization
- Cross-platform compatibility
- Additional Raylib utilities

### **Getting Started:**
```bash
cd libs/libgame
# Read the library README
cat README.md
```

## 🧬 **Contributing to libneatga**

The NEAT algorithm library needs:

### **Areas for Improvement:**
- Performance optimizations
- New mutation operators
- Visualization tools
- Additional activation functions
- Better configuration options

### **Getting Started:**
```bash
cd libs/libneatga
# Read the algorithm documentation
cat README.md
```

## 🌍 **Contributing to Le Monde Application**

The main simulation requires more careful contribution:

### **Before Starting:**
1. **Open an issue** to discuss your idea
2. **Understand the research goals**
3. **Consider educational impact**
4. **Check backward compatibility**

### **Focus Areas:**
- New creature behaviors
- Environmental features (weather, terrain)
- Performance improvements
- Analysis and visualization tools
- Educational features

### **Backward Compatibility**
⚠️ **Critical**: Changes to creature behavior must not break existing save files

- Test with multiple simulation saves
- Document any breaking changes
- Consider migration strategies
- Discuss major changes first

## 🔬 **Research Contributions**

We especially welcome contributions that:

- **Advance the science** of artificial life
- **Improve educational value** for students
- **Enable new research** directions
- **Enhance reproducibility** of results

## 📝 **Documentation Contributions**

Help improve documentation:

### **Code Documentation**
- Add Doxygen comments to functions
- Explain complex algorithms
- Document configuration options
- Provide usage examples

### **User Documentation**
- Tutorial improvements
- FAQ additions
- Troubleshooting guides
- Educational materials

## 🐛 **Reporting Issues**

### **Bug Reports**
```markdown
**Component**: libgame/libneatga/main-app
**Version**: commit hash or release
**Platform**: OS and compiler version

**Description**: Clear description of bug

**Steps to Reproduce**:
1. Step one
2. Step two
3. Step three

**Expected Behavior**: What should happen
**Actual Behavior**: What actually happens

**Additional Context**: Screenshots, logs, etc.
```

### **Feature Requests**
```markdown
**Component**: Which part of the project
**Use Case**: Why this feature is needed
**Description**: Detailed feature description
**Alternatives**: Other solutions considered
```

## ⚖️ **License Agreement**

By contributing, you agree that:

- **MIT Libraries**: Your contributions will be MIT licensed
- **Main Application**: Your contributions will be under Le Monde Research License
- **All contributions**: You have the right to submit the code
- **Future licensing**: You agree to potential future license changes

## 🙋 **Getting Help**

- **GitHub Issues**: For bugs and feature requests
- **GitHub Discussions**: For questions and community chat
- **Email**: [brayn003@gmail.com] for complex discussions

## 🎉 **Recognition**

Contributors will be:
- Listed in project acknowledgments
- Referenced in academic papers (if applicable)
- Credited in library documentation
- Invited to collaborate on research

---

**Thank you for making Le Monde better!** 🌍✨

*Together we advance the science of artificial life and evolution.* 
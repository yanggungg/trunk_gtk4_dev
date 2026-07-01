// Generated on 2013-06-04 using generator-webapp 0.1.5
'use strict';
var lrSnippet = require('grunt-contrib-livereload/lib/utils').livereloadSnippet;
var mountFolder = function (connect, dir) {
    return connect.static(require('path').resolve(dir));
};

// # Globbing
// for performance reasons we're only matching one level down:
// 'test/spec/{,*/}*.js'
// use this if you want to match all subfolders:
// 'test/spec/**/*.js'

module.exports = function (grunt) {
    // load all grunt tasks
    require('matchdep').filterDev('grunt-*').forEach(grunt.loadNpmTasks);

    // configurable paths
    var yeomanConfig = {
        app: 'app',
        dist: 'dist'
    };

    grunt.initConfig({
        yeoman: yeomanConfig,
        clean: {
            dist: ['.tmp', '<%= yeoman.dist %>/*'],
            server: '.tmp'
        },
        jshint: {
            options: {
                jshintrc: '.jshintrc'
            },
            all: [
                'Gruntfile.js',
                '<%= yeoman.app %>/scripts/{,*/}*.js',
                '!<%= yeoman.app %>/scripts/vendor/*',
                'test/spec/{,*/}*.js'
            ]
        },
        useminPrepare: {
            html: '<%= yeoman.app %>/index.html',
            options: {
                dest: '<%= yeoman.dist %>'
            }
        },
        usemin: {
            html: ['<%= yeoman.dist %>/{,*/}*.html'],
            css: ['<%= yeoman.dist %>/styles/{,*/}*.css'],
            options: {
                dirs: ['<%= yeoman.dist %>']
            }
        },
        imagemin: {
            dist: {
                files: [
                  {
                    expand: true,
                    cwd: '<%= yeoman.app %>/images',
                    src: '{,*/}*.{png,jpg,jpeg}',
                    dest: '<%= yeoman.dist %>/images'
                  },
                  {
                    expand: true,
                    cwd: '<%= yeoman.app %>/img',
                    src: '{,*/}*.{png,jpg,jpeg}',
                    dest: '<%= yeoman.dist %>/img'
                  },
                  {
                    expand: true,
                    cwd: '<%= yeoman.app %>/styles/jquery-ui',
                    src: '{,*/}*.{png,jpg,jpeg}',
                    dest: '<%= yeoman.dist %>/styles'
                  },
                  {
                    expand: true,
                    cwd: '<%= yeoman.app %>/components/bootstrap.css',
                    src: '{,*/}*.{png,jpg,jpeg}',
                    dest: '<%= yeoman.dist %>'
                  }
                ]
            }
        },
        cssmin: {
          combine: {
            files: {
              'app/styles/main.min.css': [
                'app/styles/main.css',
                'app/styles/widget.css',
                'app/styles/header.css',
                'app/styles/archive/archive-devicesetup.css', 
                'app/styles/archive/archive-new.css',
                'app/styles/archive/archive-reserved.css',
                'app/styles/archive/archive.css',
                'app/styles/live/live.css',
                'app/styles/live/live-left.css',
                'app/styles/live/live-right.css',
                'app/styles/live/live-toolbar.css',
                'app/styles/search/search.css',
                'app/styles/search/search-time.css',
                'app/styles/search/search-event.css',
                'app/styles/search/search-pos.css',
                'app/styles/search/search-dva.css',
                'app/styles/setup/setup.css',
                'app/styles/setup/setup-general.css',
                'app/styles/setup/setup-menu.css',
                'app/styles/session/session.css',
                'app/styles/info.css',
                'app/styles/login.css',
                'app/styles/ptz/ptz.css',
                'app/styles/module/player/player.css',
                'app/styles/module/slider/angular-range-slider.css',
                /*'app/styles/sprites/sprites-header.css',
                'app/styles/sprites/sprites-search.css',
                'app/styles/sprites/sprites-ptz.css',
                'app/styles/sprites/sprites-timeline.css',
                'app/styles/sprites/sprites-toolbar.css',
                'app/styles/sprites/sprites-tab.css',
                'app/styles/sprites/sprites-widget.css',
                'app/styles/sprites/sprites-archiving.css',
                'app/styles/sprites/sprites-icon.css'*/
              ]
            }
          }
        },
        htmlmin: {
            dist: {
                options: {
                    /*removeCommentsFromCDATA: true,
                    // https://github.com/yeoman/grunt-usemin/issues/44
                    //collapseWhitespace: true,
                    collapseBooleanAttributes: true,
                    removeAttributeQuotes: true,
                    removeRedundantAttributes: true,
                    useShortDoctype: true,
                    removeEmptyAttributes: true,
                    removeOptionalTags: true*/
                },
                files: [
                  {
                    expand: true,
                    cwd: '<%= yeoman.app %>',
                    src: '*.html',
                    dest: '<%= yeoman.dist %>'
                  },
                  {
                    expand: true,
                    cwd: '<%= yeoman.app %>',
                    src: 'views/*.html',
                    dest: '<%= yeoman.dist %>'
                  }
                ]
            }
        },
        concat:{
            options: {
                banner: '/ <%= grunt.template.today("yyyy-mm-dd") %> / ',  //동작 시점의 날짜가 출력
                separator: '/ concat separator /',
                stripBanners:  {
                    force: true,
                    all: true
                }
            },
            basic: {
                src: [
              'public/js/common/util.js',
              'public/js/app.js',
              'public/js/ctrl/.js'
            ],
                dest: 'public/build/result.js'
            }
        },
        copy: {
            dist: {
                files: [{
                    expand: true,
                    dot: true,
                    cwd: '<%= yeoman.app %>',
                    src: [
                        'activex',
                        'error/**',
                        'mock/**',
                        'views/**',
                        '*.{ico,txt}',
                        '.htaccess'
                    ],
                    dest: '<%= yeoman.dist %>'
                }]
            }
        },
        bower: {
            all: {
                rjsConfig: '<%= yeoman.app %>/scripts/main.js'
            }
        }
    });

    grunt.registerTask('default', [
        'clean:dist',
        //'useminPrepare',
        //'imagemin',
        //'htmlmin',
        //'concat',
        'cssmin',
        //'uglify',
        //'copy',
        //'usemin'
    ]);
};
